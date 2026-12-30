#include "sxg_voice.hpp"

#include <cstring>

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

void init_prevoice_info(const Metadata& meta, const uint8_t* base,
                        size_t available, PreVoiceInfo* info) {
    if (info == nullptr) {
        return;
    }
    *info = PreVoiceInfo{};
    if (base == nullptr || available < 2) {
        return;
    }
    info->base = base;
    info->available = available;
    info->id = base[0];
    info->flags = base[1];
    info->element_stride = element_stride_for_layout(meta.layout);
    if (has_prevoice_count_byte(meta.layout)) {
        info->element_count = static_cast<int>(base[1]);
        info->count_is_elements = true;
    } else {
        info->element_count = 1 + ((base[1] & 2u) != 0 ? 1 : 0);
        info->count_is_elements = false;
    }
}

bool metadata_map_byte(const Metadata& meta, size_t section, size_t index,
                       bool basic_voice_map, uint8_t* out) {
    if (out == nullptr) {
        return false;
    }
    if (basic_voice_map && meta.has_voice_map_appendix) {
        size_t base = 0;
        if (section <= 3) {
            base = meta.voice_map_drum_rows_offset + section * 128;
        } else if (section >= 7 && section <= 10) {
            base = meta.voice_map_bank_rows_offset + (section - 7) * 128;
        }
        if (base != 0) {
            if (index >= 128 || base + index >= meta.bytes.size()) {
                return false;
            }
            *out = meta.bytes[base + index];
            return true;
        }
    }
    if (!in_section(meta, section, index, 1)) {
        return false;
    }
    *out = meta.bytes[meta.section_offsets[section] + index];
    return true;
}

const uint8_t* find_prevoice(const Metadata& meta, uint8_t mode,
                             uint8_t bank_msb, uint8_t bank_lsb,
                             uint8_t program, PreVoiceInfo* info,
                             bool basic_voice_map) {
    size_t table_section = kSectionXGIndex;
    uint8_t row = 0;

    if (mode == 0) {
        uint8_t mapped = 0;
        if (!metadata_map_byte(meta, kSectionGSBankMsb, bank_msb,
                               basic_voice_map, &mapped)) {
            return nullptr;
        }
        if (mapped != 0xFF) {
            row = mapped;
            table_section = kSectionGSIndex;
        } else {
            row = 0;
            table_section = kSectionXGIndex;
        }
    } else if (mode == 1) {
        if (bank_msb == 121) {
            if (!metadata_map_byte(meta, kSectionXGMelodyLsb, bank_lsb,
                                   basic_voice_map, &row)) {
                return nullptr;
            }
        } else if (meta.has_msb48_row && bank_msb == 48) {
            // SXG-Create-NF "Full" tables carry the MSB 48/LSB bank row in
            // the MAP2 appendix; it is shared by both voice maps.
            const size_t p = meta.msb48_row_offset + bank_lsb;
            if (p >= meta.bytes.size()) {
                return nullptr;
            }
            row = meta.bytes[p];
        } else {
            uint8_t mapped = 0;
            if (!metadata_map_byte(meta, kSectionXGBankMsb, bank_msb,
                                   basic_voice_map, &mapped)) {
                return nullptr;
            }
            if (mapped == 1) {
                if (!metadata_map_byte(meta, kSectionXGBankLsb, bank_lsb,
                                       basic_voice_map, &row)) {
                    return nullptr;
                }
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
    if (has_32bit_prevoice_table(meta.layout)) {
        // 32-bit LE byte offset from voice bank A; bank B follows bank A in
        // the section-13/14 voice area.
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
        init_prevoice_info(meta, base, available, info);
    }
    return base;
}

bool prevoice_is_placeholder(const Metadata& meta,
                             const uint8_t* prevoice, int program) {
    if (prevoice == nullptr) {
        return true;
    }
    const bool vampire = meta.layout == RomLayout::Vampire;
    const bool tyrus = meta.layout == RomLayout::TyRus;
    if ((!vampire && !tyrus) ||
        (vampire && (program < 0 || program > 127))) {
        return false;
    }
    if (meta.section_offsets.size() <= kSectionPreVoiceBase ||
        meta.section_sizes.size() <= kSectionPreVoiceExt) {
        return false;
    }
    const size_t voices_base = meta.section_offsets[kSectionPreVoiceBase];
    const size_t voices_size = meta.section_sizes[kSectionPreVoiceBase] +
                               meta.section_sizes[kSectionPreVoiceExt];
    if (voices_base > meta.bytes.size() ||
        voices_size > meta.bytes.size() - voices_base) {
        return false;
    }
    const uint8_t* begin = meta.bytes.data() + voices_base;
    const uint8_t* end = begin + voices_size;
    if (prevoice < begin + 16 || prevoice >= end) {
        return false;
    }
    const uint8_t* name = prevoice - 16;
    if (tyrus) {
        return std::memcmp(name, "      FREE      ", 16) == 0;
    }
    if (name[0] != static_cast<uint8_t>('0' + program / 100) ||
        name[1] != static_cast<uint8_t>('0' + (program / 10) % 10) ||
        name[2] != static_cast<uint8_t>('0' + program % 10)) {
        return false;
    }
    return std::memcmp(name + 3, " = Grand Pno ", 13) == 0 ||
           std::memcmp(name + 3, " = Empty     ", 13) == 0;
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
    if (meta.layout == RomLayout::SxgBig || meta.layout == RomLayout::TyRus ||
        meta.layout == RomLayout::Vampire) {
        if (is_internal_drum_descriptor(meta, descriptor)) {
            return nullptr;  // internal sample
        }
        size_t index = 0;
        if (meta.layout == RomLayout::Vampire ||
            meta.layout == RomLayout::SxgBig) {
            // Both layouts store the external-voice table index as LE16 at
            // descriptor +16 (SxgBig internal markers use 0xFFFF).
            index = static_cast<size_t>(descriptor[16]) |
                    (static_cast<size_t>(descriptor[17]) << 8);
        } else {
            index = descriptor[17];
        }
        if (!in_section(meta, 6, index * 4, 4)) {
            return nullptr;
        }
        voice_offset = le32_at(meta.bytes, meta.section_offsets[6] + index * 4);
        voices_size = meta.section_sizes[kSectionPreVoiceBase] +
                      meta.section_sizes[kSectionPreVoiceExt];
    } else {
        if (is_internal_drum_descriptor(meta, descriptor)) {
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
    if (!pv.count_is_elements && (pv.flags & (1u << index)) == 0) {
        return nullptr;
    }
    const size_t stride =
        pv.element_stride > 0 ? static_cast<size_t>(pv.element_stride) : 78;
    const size_t offset = 2 + static_cast<size_t>(index) * stride;
    if (offset + stride > pv.available) {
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
    if (element == nullptr) {
        return nullptr;
    }
    size_t wave_index = 0;
    if (has_16bit_wave_index(meta.layout)) {
        if (element < meta.bytes.data() ||
            static_cast<size_t>(element - meta.bytes.data()) + 0x4F >
                meta.bytes.size()) {
            return nullptr;
        }
        wave_index = static_cast<size_t>(element[0]) |
                     (static_cast<size_t>(element[0x4E]) << 8);
        if (wave_index == 0xFFFFu) {
            return nullptr;
        }
    } else {
        if (element[0] == 0xFF) {
            return nullptr;
        }
        wave_index = element[0];
    }
    size_t first = 0;
    if (meta.layout == RomLayout::SxgBig) {
        // Full patched-table lookup: three 256-multisample pages. Voices in
        // bank B add 256; voices at/after bank B + wavedata-offset entry 768
        // (page-2 start) add another 256.
        const size_t voices_base = meta.section_offsets[kSectionPreVoiceBase];
        const size_t voices_size = meta.section_sizes[kSectionPreVoiceBase] +
                                   meta.section_sizes[kSectionPreVoiceExt];
        const size_t entry_count = meta.section_sizes[kSectionSampleIndex] / 4;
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
    } else if (has_32bit_sample_table(meta.layout)) {
        // TyRUS/Vampire section 15 holds direct 32-bit byte offsets into
        // section 16 (0 = unused).
        if (!in_section(meta, kSectionSampleIndex, wave_index * 4, 4)) {
            return nullptr;
        }
        const uint32_t offset =
            le32_at(meta.bytes, meta.section_offsets[kSectionSampleIndex] + wave_index * 4);
        if (offset == 0 || offset % 16 != 0 ||
            offset + 16 > meta.section_sizes[kSectionSampleRecords]) {
            return nullptr;
        }
        first = static_cast<size_t>(offset) / 16;
    } else {
        if (!in_section(meta, kSectionSampleIndex, wave_index * 2, 2)) {
            return nullptr;
        }
        const uint16_t selector =
            le16_at(meta.bytes, meta.section_offsets[kSectionSampleIndex] +
                                    wave_index * 2);
        if (is_variant_layout(meta.layout)) {
            if (selector == 0xFFFFu || selector % 16 != 0) {
                return nullptr;
            }
            first = static_cast<size_t>(selector) / 16;
        } else {
            first = selector >> 4;
        }
    }
    const size_t sec16 = meta.section_offsets[kSectionSampleRecords];
    for (size_t i = first; i < meta.records.size(); ++i) {
        if (i * 16 + 16 > meta.section_sizes[kSectionSampleRecords]) {
            break;
        }
        const uint8_t raw15 = meta.bytes[sec16 + i * 16 + 15];
        if ((raw15 & 0x7Fu) < note && static_cast<int8_t>(raw15) >= 0) {
            continue;
        }
        return &meta.records[i];
    }
    return nullptr;
}

}  // namespace sxg
