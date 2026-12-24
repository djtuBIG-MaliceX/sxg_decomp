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

uint32_t le32_at(const std::vector<uint8_t>& bytes, size_t offset) {
    return static_cast<uint32_t>(bytes[offset]) |
           (static_cast<uint32_t>(bytes[offset + 1]) << 8) |
           (static_cast<uint32_t>(bytes[offset + 2]) << 16) |
           (static_cast<uint32_t>(bytes[offset + 3]) << 24);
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
        } else if (meta.big_layout && meta.has_msb48_row && bank_msb == 48) {
            // SXG-Create-NF "Full" tables carry the MSB 48/LSB bank row in
            // the MAP2 appendix; 0 selects the silent bank.
            const size_t p = meta.msb48_row_offset + bank_lsb;
            if (p >= meta.bytes.size()) {
                return nullptr;
            }
            row = meta.bytes[p];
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
    const uint8_t* base = nullptr;
    size_t available = 0;
    if (meta.big_layout) {
        // Big layout: 32-bit LE byte offset from voice bank A; bank B follows
        // bank A in the section-13/14 voice area.
        const size_t table_byte = table_index * 4;
        if (!in_section(meta, table_section, table_byte, 4)) {
            return nullptr;
        }
        const uint32_t voice_offset =
            le32_at(meta.bytes, meta.section_offsets[table_section] + table_byte);
        const size_t voices_base = meta.section_offsets[kSectionPreVoiceBase];
        const size_t voices_size =
            meta.section_sizes[kSectionPreVoiceBase] +
            meta.section_sizes[kSectionPreVoiceExt];
        if (voices_base > meta.bytes.size() ||
            voices_size > meta.bytes.size() - voices_base ||
            voice_offset >= voices_size || voices_size - voice_offset < 2) {
            return nullptr;
        }
        base = meta.bytes.data() + voices_base + voice_offset;
        available = voices_size - voice_offset;
    } else {
        const size_t table_byte = table_index * 2;
        if (!in_section(meta, table_section, table_byte, 2)) {
            return nullptr;
        }
        const uint16_t selector =
            le16_at(meta.bytes, meta.section_offsets[table_section] + table_byte);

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
        base = meta.bytes.data() + meta.section_offsets[section] + offset;
        available = meta.section_sizes[section] - offset;
    }
    if (info != nullptr) {
        info->base = base;
        info->available = available;
        info->id = base[0];
        info->flags = base[1];
        info->element_count = 1 + ((base[1] & 2u) != 0 ? 1 : 0);
    }
    return base;
}

const uint8_t* find_drum_ext_voice(const Metadata& meta,
                                   const uint8_t* descriptor,
                                   size_t* available_out) {
    if (descriptor == nullptr) {
        return nullptr;
    }
    const size_t voices_base = meta.section_offsets[kSectionPreVoiceBase];
    uint32_t voice_offset = 0;
    size_t voices_size = 0;
    if (meta.big_layout) {
        if (descriptor[17] == 0xFF) {
            return nullptr;  // internal sample
        }
        const size_t index = static_cast<size_t>(descriptor[16]) |
                             (static_cast<size_t>(descriptor[17]) << 8);
        if (!in_section(meta, 6, index * 4, 4)) {
            return nullptr;
        }
        voice_offset = le32_at(meta.bytes, meta.section_offsets[6] + index * 4);
        voices_size = meta.section_sizes[kSectionPreVoiceBase] +
                      meta.section_sizes[kSectionPreVoiceExt];
    } else {
        if (descriptor[16] == 0xFF) {
            return nullptr;  // internal sample
        }
        const size_t index = descriptor[17];
        if (!in_section(meta, 6, index * 2, 2)) {
            return nullptr;
        }
        voice_offset = le16_at(meta.bytes, meta.section_offsets[6] + index * 2);
        voices_size = meta.section_sizes[kSectionPreVoiceBase];
    }
    if (voices_base > meta.bytes.size() ||
        voices_size > meta.bytes.size() - voices_base ||
        voice_offset >= voices_size || voices_size - voice_offset < 2) {
        return nullptr;
    }
    if (available_out != nullptr) {
        *available_out = voices_size - voice_offset;
    }
    return meta.bytes.data() + voices_base + voice_offset;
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
    size_t first = 0;
    if (meta.big_layout) {
        // Full patched-table lookup: three 256-multisample pages. Voices in
        // bank B add 256; voices at/after bank B + wavedata-offset entry 768
        // (page-2 start) add another 256.
        const size_t voices_base = meta.section_offsets[kSectionPreVoiceBase];
        const size_t voices_size = meta.section_sizes[kSectionPreVoiceBase] +
                                   meta.section_sizes[kSectionPreVoiceExt];
        const size_t entry_count = meta.section_sizes[kSectionSampleIndex] / 4;
        size_t wave_index = element[0];
        if (voices_base <= meta.bytes.size() &&
            static_cast<size_t>(element - meta.bytes.data()) >= voices_base &&
            static_cast<size_t>(element - meta.bytes.data()) <
                voices_base + voices_size) {
            const size_t voice_rel =
                static_cast<size_t>(element - meta.bytes.data()) - voices_base;
            if (entry_count > 256 &&
                voice_rel >= meta.section_sizes[kSectionPreVoiceBase]) {
                wave_index += 256;
            }
            if (entry_count > 512 &&
                in_section(meta, kSectionSampleIndex, 768 * 4, 4)) {
                const uint32_t page2_start =
                    le32_at(meta.bytes, meta.section_offsets[kSectionSampleIndex] + 768 * 4);
                if (voice_rel >= meta.section_sizes[kSectionPreVoiceBase] +
                                      static_cast<size_t>(page2_start)) {
                    wave_index += 256;
                }
            }
        }
        if (!in_section(meta, kSectionSampleIndex, wave_index * 4, 4)) {
            return nullptr;
        }
        const uint32_t selector =
            le32_at(meta.bytes, meta.section_offsets[kSectionSampleIndex] + wave_index * 4);
        first = static_cast<size_t>(selector) / 16;
    } else {
        if (!in_section(meta, kSectionSampleIndex, static_cast<size_t>(element[0]) * 2, 2)) {
            return nullptr;
        }
        const uint16_t selector =
            le16_at(meta.bytes, meta.section_offsets[kSectionSampleIndex] +
                                    static_cast<size_t>(element[0]) * 2);
        first = selector >> 4;
    }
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
