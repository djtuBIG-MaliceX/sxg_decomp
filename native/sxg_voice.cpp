#include "sxg_voice.hpp"

namespace sxg {

namespace {

constexpr size_t kSectionGSBankMsb = 7;
constexpr size_t kSectionXGBankMsb = 8;
constexpr size_t kSectionXGBankLsb = 9;
constexpr size_t kSectionXGMelodyLsb = 10;
constexpr size_t kSectionGSIndex = 11;
constexpr size_t kSectionXGIndex = 12;
constexpr size_t kSectionPreVoiceBase = 13;
constexpr size_t kSectionPreVoiceExt = 14;
constexpr size_t kSectionSampleIndex = 15;
constexpr size_t kSectionSampleRecords = 16;

uint16_t le16_at(const std::vector<uint8_t>& bytes, size_t offset) {
    return static_cast<uint16_t>(bytes[offset]) |
           static_cast<uint16_t>(static_cast<uint16_t>(bytes[offset + 1]) << 8);
}

bool in_section(const Metadata& meta, size_t section, size_t offset, size_t need) {
    if (section >= meta.section_offsets.size()) {
        return false;
    }
    const size_t base = meta.section_offsets[section];
    const size_t size = meta.section_sizes[section];
    return offset <= size && need <= size - offset && base + offset + need <= meta.bytes.size();
}

}  // namespace

const uint8_t* find_prevoice(const Metadata& meta, uint8_t mode,
                             uint8_t bank_msb, uint8_t bank_lsb,
                             uint8_t program, PreVoiceInfo* info) {
    size_t table_section = kSectionXGIndex;
    uint8_t row = 0;

    if (mode == 0) {
        if (!in_section(meta, kSectionGSBankMsb, bank_msb, 1)) {
            return nullptr;
        }
        const uint8_t mapped = meta.bytes[meta.section_offsets[kSectionGSBankMsb] + bank_msb];
        if (mapped != 0xFF) {
            row = mapped;
            table_section = kSectionGSIndex;
        } else {
            row = 0;
            table_section = kSectionXGIndex;
        }
    } else if (mode == 1) {
        if (bank_msb == 121) {
            if (!in_section(meta, kSectionXGMelodyLsb, bank_lsb, 1)) {
                return nullptr;
            }
            row = meta.bytes[meta.section_offsets[kSectionXGMelodyLsb] + bank_lsb];
        } else {
            if (!in_section(meta, kSectionXGBankMsb, bank_msb, 1)) {
                return nullptr;
            }
            const uint8_t mapped = meta.bytes[meta.section_offsets[kSectionXGBankMsb] + bank_msb];
            if (mapped == 1) {
                if (!in_section(meta, kSectionXGBankLsb, bank_lsb, 1)) {
                    return nullptr;
                }
                row = meta.bytes[meta.section_offsets[kSectionXGBankLsb] + bank_lsb];
            } else {
                row = mapped;
            }
        }
        table_section = kSectionXGIndex;
    } else {
        row = 0;
        table_section = kSectionXGIndex;
    }

    const size_t table_index = static_cast<size_t>(row) * 128 + program;
    const size_t table_byte = table_index * 2;
    if (!in_section(meta, table_section, table_byte, 2)) {
        return nullptr;
    }
    const uint16_t selector = le16_at(meta.bytes, meta.section_offsets[table_section] + table_byte);

    size_t section;
    size_t offset;
    if (selector > 0x8000u) {
        section = kSectionPreVoiceExt;
        offset = static_cast<size_t>(selector & 0x7FFFu) * 2;
    } else {
        section = kSectionPreVoiceBase;
        offset = static_cast<size_t>(selector) * 2;
    }
    if (!in_section(meta, section, offset, 2)) {
        return nullptr;
    }

    const uint8_t* base = meta.bytes.data() + meta.section_offsets[section] + offset;
    const size_t available = meta.section_sizes[section] - offset;
    if (info != nullptr) {
        info->base = base;
        info->available = available;
        info->id = base[0];
        info->flags = base[1];
        info->element_count = 1 + ((base[1] & 2u) != 0 ? 1 : 0);
    }
    return base;
}

const uint8_t* prevoice_element(const PreVoiceInfo& pv, int index) {
    if (index < 0 || index >= pv.element_count || pv.base == nullptr) {
        return nullptr;
    }
    if ((pv.flags & (1u << index)) == 0) {
        return nullptr;
    }
    const size_t offset = 2 + static_cast<size_t>(index) * 78;
    if (offset + 78 > pv.available) {
        return nullptr;
    }
    return pv.base + offset;
}

VoiceSampleBounds voice_sample_bounds(const SampleRecord& rec) {
    const int64_t scale = rec.scale();
    const int64_t anchor = rec.anchor;
    const int64_t start = anchor - scale * static_cast<int64_t>(rec.a_before);
    const int64_t end = anchor + scale * static_cast<int64_t>(rec.b_after);
    int64_t loop_start = start + scale;
    if (loop_start >= end) {
        loop_start = (anchor == end) ? start : anchor;
    }
    return {start, loop_start, anchor, end};
}

const SampleRecord* find_sample_record(const Metadata& meta,
                                       const uint8_t* element,
                                       uint8_t note) {
    if (element == nullptr || element[0] == 0xFF) {
        return nullptr;
    }
    if (!in_section(meta, kSectionSampleIndex, static_cast<size_t>(element[0]) * 2, 2)) {
        return nullptr;
    }
    const uint16_t selector =
        le16_at(meta.bytes, meta.section_offsets[kSectionSampleIndex] +
                                static_cast<size_t>(element[0]) * 2);
    const size_t first = selector >> 4;
    const size_t sec16 = meta.section_offsets[kSectionSampleRecords];
    for (size_t i = first; i < meta.records.size(); ++i) {
        const uint8_t raw15 = meta.bytes[sec16 + i * 16 + 15];
        if ((raw15 & 0x7Fu) < note && static_cast<int8_t>(raw15) >= 0) {
            continue;
        }
        return &meta.records[i];
    }
    return nullptr;
}

}  // namespace sxg
