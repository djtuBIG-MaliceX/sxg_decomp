#include "sxg_sgp2.hpp"

#include <algorithm>
#include <cstdlib>
#include <cstring>

namespace sxg::sgp2 {

namespace {

uint32_t le32(const uint8_t* p) {
    return static_cast<uint32_t>(p[0]) |
           (static_cast<uint32_t>(p[1]) << 8) |
           (static_cast<uint32_t>(p[2]) << 16) |
           (static_cast<uint32_t>(p[3]) << 24);
}

uint16_t le16(const uint8_t* p) {
    return static_cast<uint16_t>(static_cast<uint16_t>(p[0]) |
                                 (static_cast<uint16_t>(p[1]) << 8));
}

uint32_t be31(const uint8_t* p) {
    const uint32_t v = (static_cast<uint32_t>(p[0]) << 24) |
                       (static_cast<uint32_t>(p[1]) << 16) |
                       (static_cast<uint32_t>(p[2]) << 8) |
                       static_cast<uint32_t>(p[3]);
    return v & 0x7FFFFFFFu;
}

int signed7(uint8_t value) {
    const int v = value & 0x7Fu;
    return (v & 0x40) ? (v - 128) : v;
}

int8_t signed8(uint8_t value) {
    return static_cast<int8_t>(value);
}

uint8_t rol4(uint8_t v) {
    return static_cast<uint8_t>((v << 4) | (v >> 4));
}

uint8_t ror4(uint8_t v) {
    return static_cast<uint8_t>((v >> 4) | (v << 4));
}

int clamp_key(int v) {
    if (v > 127) return 127;
    if (v < 0) return 0;
    return v;
}

// sub_1002BFA0 key transform for one group.
int group_key(const ZoneGroup& group, uint8_t note) {
    const int base_shift = signed7(group.transpose_raw);
    const int center = static_cast<int>(group.key_center);
    const int mode = static_cast<int>(group.scale_mode & 7u);
    static constexpr int kScale[8] = {100, 50, 20, 10, 5, 0, 0, 0};
    int key = 0;
    if (mode == 0) {
        key = note;
    } else if (mode == 5) {
        key = center;
    } else if (mode >= 1 && mode <= 4) {
        const int diff = static_cast<int8_t>(
            static_cast<uint8_t>(static_cast<int>(note) - center));
        if (diff >= 0) {
            key = center + (diff * kScale[mode]) / 100;
        } else {
            const int mag = -diff * kScale[mode];
            int steps = mag / 100;
            if (mag % 100 != 0) {
                ++steps;
            }
            key = center - steps;
        }
    } else {
        key = note;
    }
    return clamp_key(base_shift + key);
}

}  // namespace

bool is_metadata(const std::vector<uint8_t>& data) {
    return data.size() >= 0x40 && std::memcmp(data.data(), "UTG VPRM", 8) == 0;
}

int SampleRecord::pitch_offset() const {
    return signed7(byte3);
}

Metadata Metadata::parse(const std::vector<uint8_t>& data) {
    if (!is_metadata(data)) {
        throw std::runtime_error("not an SGP2 UTG VPRM metadata file");
    }
    Metadata meta;
    meta.bytes = data;
    for (size_t i = 0; i < 10; ++i) {
        meta.offsets[i] = le32(data.data() + 0x18 + i * 4);
        meta.present[i] = meta.offsets[i] != 0xFFFFFFFFu;
    }
    for (size_t i = 0; i < 10; ++i) {
        if (!meta.present[i]) {
            meta.section_sizes[i] = 0;
            continue;
        }
        const uint32_t start = meta.offsets[i];
        if (start < 0x40 || start > data.size()) {
            throw std::runtime_error("SGP2 section offset out of range");
        }
        uint32_t end = static_cast<uint32_t>(data.size());
        for (size_t j = i + 1; j < 10; ++j) {
            if (meta.present[j] && meta.offsets[j] > start) {
                end = meta.offsets[j];
                break;
            }
        }
        if (end < start || end > data.size()) {
            throw std::runtime_error("SGP2 section size out of range");
        }
        meta.section_sizes[i] = end - start;
    }

    // Section 0: 128x128 bank map.
    if (!meta.present[0] || meta.section_sizes[0] < 128u * 128u) {
        throw std::runtime_error("SGP2 missing bank map section");
    }
    meta.bank_map = meta.bytes.data() + meta.offsets[0];
    meta.bank_map_size = meta.section_sizes[0];

    // Section 1: 87x128 program -> voice index map.
    if (!meta.present[1] || meta.section_sizes[1] < 87u * 128u * 2u) {
        throw std::runtime_error("SGP2 missing program map section");
    }
    meta.program_rows = meta.section_sizes[1] / (128u * 2u);
    const size_t prog_count = meta.program_rows * 128u;
    meta.program_map.resize(prog_count);
    for (size_t i = 0; i < prog_count; ++i) {
        meta.program_map[i] = le16(data.data() + meta.offsets[1] + i * 2);
    }

    // Section 2: offsets -> voice records.
    if (!meta.present[2]) {
        throw std::runtime_error("SGP2 missing voice section");
    }
    {
        const uint32_t table = meta.offsets[2];
        if (table + 4 > data.size()) {
            throw std::runtime_error("SGP2 voice table out of range");
        }
        const uint32_t first = le32(data.data() + table);
        if (first <= table || first > data.size() ||
            ((first - table) % 4u) != 0) {
            throw std::runtime_error("SGP2 invalid voice offset table");
        }
        const size_t count = (first - table) / 4u;
        std::vector<uint32_t> offs(count);
        for (size_t i = 0; i < count; ++i) {
            offs[i] = le32(data.data() + table + i * 4);
        }
        meta.voices.reserve(count);
        for (size_t i = 0; i < count; ++i) {
            Voice voice;
            voice.offset = offs[i];
            voice.size = (i + 1 < count ? offs[i + 1]
                                        : (meta.present[3] ? meta.offsets[3]
                                                           : static_cast<uint32_t>(data.size()))) -
                         offs[i];
            if (voice.offset > data.size() || voice.size < 16 ||
                voice.offset + voice.size > data.size()) {
                throw std::runtime_error("SGP2 voice record out of range");
            }
            const uint8_t* p = data.data() + voice.offset;
            std::memcpy(voice.header.data(), p, 16);
            voice.type = p[0];
            voice.field1 = p[1];
            voice.group_count = p[2];
            size_t pos = 16;
            for (size_t g = 0; g < voice.group_count; ++g) {
                if (pos + ZoneGroup::kSize > voice.size) {
                    throw std::runtime_error("SGP2 truncated voice group");
                }
                ZoneGroup group;
                std::memcpy(group.raw.data(), p + pos, ZoneGroup::kSize);
                pos += ZoneGroup::kSize;
                group.index = group.raw[0];
                group.entry_count = group.raw[1];
                group.transpose_raw = group.raw[2];
                group.key_center = group.raw[3];
                group.scale_raw = group.raw[4];
                group.scale_mode = static_cast<uint8_t>(group.raw[4] & 7u);
                for (size_t e = 0; e < group.entry_count; ++e) {
                    if (pos + ZoneEntry::kSize > voice.size) {
                        throw std::runtime_error("SGP2 truncated voice zone");
                    }
                    ZoneEntry entry;
                    std::memcpy(entry.raw.data(), p + pos, ZoneEntry::kSize);
                    pos += ZoneEntry::kSize;
                    entry.key_high = entry.raw[0];
                    entry.key_low = entry.raw[1];
                    entry.vel_high = entry.raw[2];
                    entry.vel_low = entry.raw[3];
                    entry.byte4 = entry.raw[4];
                    entry.byte5 = entry.raw[5];
                    entry.layer_mask = entry.raw[6];
                    entry.byte7 = entry.raw[7];
                    entry.field8 = le32(entry.raw.data() + 8);
                    entry.param_index = le32(entry.raw.data() + 12);
                    group.entries.push_back(entry);
                }
                voice.groups.push_back(std::move(group));
            }
            meta.voices.push_back(std::move(voice));
        }
    }

    // Section 3: offsets -> variable-size parameter records.
    if (!meta.present[3]) {
        throw std::runtime_error("SGP2 missing parameter section");
    }
    {
        const uint32_t table = meta.offsets[3];
        if (table + 4 > data.size()) {
            throw std::runtime_error("SGP2 parameter table out of range");
        }
        const uint32_t first = le32(data.data() + table);
        if (first <= table || first > data.size() ||
            ((first - table) % 4u) != 0) {
            throw std::runtime_error("SGP2 invalid parameter offset table");
        }
        const size_t count = (first - table) / 4u;
        const uint32_t limit = meta.present[6] ? meta.offsets[6]
                                               : static_cast<uint32_t>(data.size());
        std::vector<uint32_t> offs(count);
        for (size_t i = 0; i < count; ++i) {
            offs[i] = le32(data.data() + table + i * 4);
        }
        meta.params.reserve(count);
        for (size_t i = 0; i < count; ++i) {
            ParamRecord rec;
            rec.offset = offs[i];
            rec.size = (i + 1 < count ? offs[i + 1] : limit) - offs[i];
            if (rec.offset > data.size() || rec.size < ParamRecord::kHeaderSize ||
                rec.offset + rec.size > data.size()) {
                throw std::runtime_error("SGP2 parameter record out of range");
            }
            const uint8_t* p = data.data() + rec.offset;
            std::memcpy(rec.header.data(), p, ParamRecord::kHeaderSize);
            rec.field4 = le16(p + 4);
            rec.sample_index = le16(p + 6);
            rec.secondary_sample_index = le16(p + 8);
            rec.field10 = le16(p + 10);
            meta.params.push_back(rec);
        }
    }

    // Section 4: 4 x 128 key-zone curves.
    if (meta.present[4]) {
        meta.section4.assign(data.begin() + meta.offsets[4],
                             data.begin() + meta.offsets[4] + meta.section_sizes[4]);
    }
    // Section 5: 1064 x 128 velocity-zone curves.
    if (meta.present[5]) {
        meta.section5.assign(data.begin() + meta.offsets[5],
                             data.begin() + meta.offsets[5] + meta.section_sizes[5]);
    }
    // Section 6: 20-byte sample records.
    if (!meta.present[6] || meta.section_sizes[6] < SampleRecord::kSize) {
        throw std::runtime_error("SGP2 missing sample section");
    }
    {
        const size_t count = meta.section_sizes[6] / SampleRecord::kSize;
        meta.samples.reserve(count);
        for (size_t i = 0; i < count; ++i) {
            SampleRecord rec;
            const uint8_t* p = data.data() + meta.offsets[6] +
                               i * SampleRecord::kSize;
            std::memcpy(rec.raw.data(), p, SampleRecord::kSize);
            rec.field0 = static_cast<uint32_t>(p[0]) |
                         (static_cast<uint32_t>(p[1]) << 8) |
                         (static_cast<uint32_t>(p[2]) << 16);
            rec.byte3 = p[3];
            rec.byte4 = p[4];
            rec.byte5 = p[5];
            rec.byte6 = p[6];
            rec.byte7 = p[7];
            rec.anchor_words = le32(p + 8);
            rec.attack_samples = le32(p + 12);
            rec.loop_samples = le32(p + 16);
            meta.samples.push_back(rec);
        }
    }
    // Section 8: drum setup (18 kits x 79 notes x 24 bytes).
    if (meta.present[8]) {
        const size_t count = meta.section_sizes[8] / DrumSetupEntry::kSize;
        meta.drum_setup.resize(count);
        for (size_t i = 0; i < count; ++i) {
            std::memcpy(meta.drum_setup[i].raw.data(),
                        data.data() + meta.offsets[8] +
                            i * DrumSetupEntry::kSize,
                        DrumSetupEntry::kSize);
        }
    }
    return meta;
}

const uint8_t* Metadata::section_data(size_t index) const {
    if (index >= 10 || !present[index]) {
        return nullptr;
    }
    return bytes.data() + offsets[index];
}

uint32_t Metadata::section_size(size_t index) const {
    return index < 10 ? section_sizes[index] : 0;
}

const SampleRecord* Metadata::sample(uint16_t index) const {
    return index < samples.size() ? &samples[index] : nullptr;
}

bool Metadata::has_bank_row(uint8_t bank_msb, uint8_t bank_lsb) const {
    const uint8_t* map = section_data(0);
    if (map == nullptr || section_size(0) < 128u * 128u || program_rows == 0) {
        return false;
    }
    return map[static_cast<size_t>(bank_msb) * 128u + bank_lsb] <
           program_rows;
}

bool Metadata::lookup_voice(uint8_t bank_msb, uint8_t bank_lsb,
                            uint8_t program, uint16_t* voice_index) const {
    const uint8_t* map = section_data(0);
    if (map == nullptr || section_size(0) < 128u * 128u || program_rows == 0) {
        return false;
    }
    const uint8_t row = map[static_cast<size_t>(bank_msb) * 128u + bank_lsb];
    if (row >= program_rows) {
        return false;
    }
    const uint16_t idx =
        program_map[static_cast<size_t>(row) * 128u + (program & 0x7Fu)];
    if (idx == 0xFFFFu || idx >= voices.size()) {
        return false;
    }
    if (voice_index != nullptr) {
        *voice_index = idx;
    }
    return true;
}

uint32_t Metadata::param_record_offset(uint32_t param_index) const {
    if (param_index >= params.size()) {
        return 0;
    }
    return params[param_index].offset;
}

uint32_t Metadata::param_leaf_block(uint32_t param_index) const {
    uint32_t rec = param_record_offset(param_index);
    if (rec == 0) {
        return 0;
    }
    for (int guard = 0; guard < 64; ++guard) {
        if (rec + 16 > bytes.size()) {
            return 0;
        }
        if (static_cast<int8_t>(bytes[rec + 12]) >= 0) {
            return rec + 12;
        }
        const uint32_t next = be31(bytes.data() + rec + 12);
        rec = param_record_offset(next);
        if (rec == 0) {
            return 0;
        }
    }
    return 0;
}

uint32_t Metadata::param_base_block(uint32_t param_index) const {
    uint32_t rec = param_record_offset(param_index);
    if (rec == 0) {
        return 0;
    }
    for (int guard = 0; guard < 64; ++guard) {
        if (rec + 16 > bytes.size()) {
            return 0;
        }
        uint32_t block = rec + (static_cast<int8_t>(bytes[rec + 12]) >= 0 ? 28u
                                                                           : 16u);
        if (block + 4 > bytes.size()) {
            return 0;
        }
        if (static_cast<int8_t>(bytes[block]) >= 0) {
            return block;
        }
        const uint32_t next = be31(bytes.data() + block);
        rec = param_record_offset(next);
        if (rec == 0) {
            return 0;
        }
    }
    return 0;
}

uint32_t Metadata::param_sub_block(uint32_t param_index) const {
    uint32_t rec = param_record_offset(param_index);
    if (rec == 0) {
        return 0;
    }
    for (int guard = 0; guard < 64; ++guard) {
        if (rec + 16 > bytes.size()) {
            return 0;
        }
        const uint32_t v5 = rec +
            (static_cast<int8_t>(bytes[rec + 12]) >= 0 ? 28u : 16u);
        if (v5 + 4 > bytes.size()) {
            return 0;
        }
        const uint32_t child = v5 +
            (static_cast<int8_t>(bytes[v5]) >= 0 ? 28u : 4u);
        if (child + 4 > bytes.size()) {
            return 0;
        }
        if (static_cast<int8_t>(bytes[child]) >= 0) {
            return child;
        }
        const uint32_t next = be31(bytes.data() + child);
        rec = param_record_offset(next);
        if (rec == 0) {
            return 0;
        }
    }
    return 0;
}

uint32_t Metadata::param_deep_block(uint32_t param_index) const {
    uint32_t rec = param_record_offset(param_index);
    if (rec == 0) {
        return 0;
    }
    for (int guard = 0; guard < 64; ++guard) {
        if (rec + 16 > bytes.size()) {
            return 0;
        }
        const uint32_t v5 = rec +
            (static_cast<int8_t>(bytes[rec + 12]) >= 0 ? 28u : 16u);
        if (v5 + 4 > bytes.size()) {
            return 0;
        }
        const uint32_t v6 = v5 +
            (static_cast<int8_t>(bytes[v5]) >= 0 ? 28u : 4u);
        if (v6 + 4 > bytes.size()) {
            return 0;
        }
        const uint32_t result = v6 +
            (static_cast<int8_t>(bytes[v6]) >= 0 ? 36u : 4u);
        if (result + 4 > bytes.size()) {
            return 0;
        }
        if (static_cast<int8_t>(bytes[result]) >= 0) {
            return result;
        }
        const uint32_t next = be31(bytes.data() + result);
        rec = param_record_offset(next);
        if (rec == 0) {
            return 0;
        }
    }
    return 0;
}

uint8_t Metadata::curve_byte(uint16_t curve_index, uint8_t position) const {
    const size_t offset =
        static_cast<size_t>(curve_index) * 128u + static_cast<size_t>(position);
    if (offset >= section5.size()) {
        return 0;
    }
    return section5[offset];
}

std::vector<EntryMatch> Metadata::find_entries(uint16_t voice_index,
                                               uint8_t note, uint8_t velocity,
                                               uint8_t layer_mask) const {
    std::vector<EntryMatch> out;
    if (voice_index >= voices.size()) {
        return out;
    }
    const Voice& voice = voices[voice_index];
    for (size_t gi = 0; gi < voice.groups.size(); ++gi) {
        const ZoneGroup& group = voice.groups[gi];
        const int key = group_key(group, note);
        for (size_t ei = 0; ei < group.entries.size(); ++ei) {
            const ZoneEntry& entry = group.entries[ei];
            if (key < entry.key_low || key > entry.key_high) {
                continue;
            }
            if (velocity < entry.vel_low || velocity > entry.vel_high) {
                continue;
            }
            if (!((layer_mask == 0 && entry.layer_mask == 0) ||
                  (layer_mask & entry.layer_mask) != 0)) {
                continue;
            }
            EntryMatch match;
            match.voice_index = voice_index;
            match.group_index = gi;
            match.entry_index = ei;
            match.key = static_cast<uint8_t>(key);
            out.push_back(match);
        }
    }
    return out;
}

std::vector<uint8_t> stage1_decrypt(const std::vector<uint8_t>& encrypted) {
    std::vector<uint8_t> out(encrypted.size());
    uint8_t flip = 0x5B;
    for (size_t i = 0; i < encrypted.size(); ++i) {
        const uint8_t t = static_cast<uint8_t>(encrypted[i] ^ flip ^
                                               static_cast<uint8_t>(i));
        out[i] = rol4(t);
        flip = static_cast<uint8_t>(~flip);
    }
    return out;
}

std::vector<uint8_t> stage1_encrypt(const std::vector<uint8_t>& stage1) {
    std::vector<uint8_t> out(stage1.size());
    uint8_t flip = 0x5B;
    for (size_t i = 0; i < stage1.size(); ++i) {
        const uint8_t t = ror4(stage1[i]);
        out[i] = static_cast<uint8_t>(t ^ flip ^ static_cast<uint8_t>(i));
        flip = static_cast<uint8_t>(~flip);
    }
    return out;
}

std::vector<uint8_t> decrypt_wave_plain(const std::vector<uint8_t>& encrypted) {
    auto s1 = stage1_decrypt(encrypted);
    for (size_t i = 0; i + 1 < s1.size(); i += 2) {
        std::swap(s1[i], s1[i + 1]);
    }
    return s1;
}

std::vector<uint8_t> decrypt_wave_runtime(const std::vector<uint8_t>& encrypted) {
    auto plain = decrypt_wave_plain(encrypted);
    for (uint8_t& b : plain) {
        b ^= 0x5A;
    }
    return plain;
}

std::vector<uint8_t> encrypt_wave_plain(const std::vector<uint8_t>& plain) {
    std::vector<uint8_t> swapped = plain;
    for (size_t i = 0; i + 1 < swapped.size(); i += 2) {
        std::swap(swapped[i], swapped[i + 1]);
    }
    return stage1_encrypt(swapped);
}

std::vector<uint8_t> sample_pcm_bytes(const SampleRecord& record,
                                      const std::vector<uint8_t>& wave_plain) {
    const int64_t start_signed = record.start_byte();
    const uint64_t end_u = record.end_byte();
    if (start_signed < 0 || end_u <= static_cast<uint64_t>(start_signed)) {
        return {};
    }
    size_t start = static_cast<size_t>(start_signed);
    size_t end = static_cast<size_t>(end_u);
    if (start >= wave_plain.size()) {
        return {};
    }
    end = std::min(end, wave_plain.size());
    if (end <= start) {
        return {};
    }
    return std::vector<uint8_t>(wave_plain.begin() + start,
                                wave_plain.begin() + end);
}


namespace {

double pcm_smoothness(const std::vector<uint8_t>& wave,
                      const Metadata& metadata) {
    long long diff_sum = 0;
    size_t diff_count = 0;
    size_t inspected = 0;
    for (const auto& rec : metadata.samples) {
        const int64_t start_signed = rec.start_byte();
        const uint64_t end_u = rec.end_byte();
        if (start_signed < 0 || end_u <= static_cast<uint64_t>(start_signed)) {
            continue;
        }
        const size_t start = static_cast<size_t>(start_signed);
        const size_t end = static_cast<size_t>(
            std::min<uint64_t>(end_u, wave.size()));
        if (end < start + 4) {
            continue;
        }
        const size_t frames = std::min<size_t>((end - start) / 2, 256);
        for (size_t i = 1; i < frames; ++i) {
            const int16_t prev = static_cast<int16_t>(
                static_cast<uint16_t>(wave[start + (i - 1) * 2]) |
                (static_cast<uint16_t>(wave[start + (i - 1) * 2 + 1]) << 8));
            const int16_t cur = static_cast<int16_t>(
                static_cast<uint16_t>(wave[start + i * 2]) |
                (static_cast<uint16_t>(wave[start + i * 2 + 1]) << 8));
            diff_sum += std::abs(static_cast<int>(cur) - static_cast<int>(prev));
            ++diff_count;
        }
        if (++inspected >= 64) {
            break;
        }
    }
    if (diff_count == 0) {
        return 1e300;
    }
    return static_cast<double>(diff_sum) / static_cast<double>(diff_count);
}

}  // namespace

std::vector<uint8_t> decode_wave_auto(const Metadata& metadata,
                                      const std::vector<uint8_t>& wave) {
    auto encrypted_plain = decrypt_wave_plain(wave);
    std::vector<uint8_t> raw_plain = wave;
    std::vector<uint8_t> xor_in = wave;
    for (uint8_t& b : xor_in) {
        b ^= 0x5A;
    }
    struct Candidate {
        const std::vector<uint8_t>* data;
        bool from_raw;
    };
    // Raw and XOR buffers are already plain PCM candidates; encrypted_plain
    // handles the shipped two-stage ROM.
    const Candidate candidates[] = {
        {&raw_plain, true},
        {&xor_in, true},
        {&encrypted_plain, false},
    };
    double best = 1e300;
    const std::vector<uint8_t>* best_data = &raw_plain;
    for (const auto& candidate : candidates) {
        const double score = pcm_smoothness(*candidate.data, metadata);
        if (score < best) {
            best = score;
            best_data = candidate.data;
        }
    }
    return *best_data;
}

}  // namespace sxg::sgp2
