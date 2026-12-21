#include "sxg_rom.hpp"

#include <algorithm>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>

namespace sxg {

namespace {

uint32_t be24(const uint8_t* p) {
    return (static_cast<uint32_t>(p[0]) << 16) |
           (static_cast<uint32_t>(p[1]) << 8) |
           static_cast<uint32_t>(p[2]);
}

uint32_t le32(const uint8_t* p) {
    return static_cast<uint32_t>(p[0]) |
           (static_cast<uint32_t>(p[1]) << 8) |
           (static_cast<uint32_t>(p[2]) << 16) |
           (static_cast<uint32_t>(p[3]) << 24);
}

std::string c_string(const uint8_t* p, size_t n) {
    size_t len = 0;
    while (len < n && p[len] != 0) {
        ++len;
    }
    return std::string(reinterpret_cast<const char*>(p), len);
}

std::vector<std::pair<size_t, size_t>> union_ranges(
    std::vector<std::pair<size_t, size_t>> ranges) {
    ranges.erase(
        std::remove_if(ranges.begin(), ranges.end(),
                       [](const auto& r) { return r.second <= r.first; }),
        ranges.end());
    std::sort(ranges.begin(), ranges.end());
    std::vector<std::pair<size_t, size_t>> out;
    for (const auto& r : ranges) {
        if (out.empty() || r.first > out.back().second) {
            out.push_back(r);
        } else if (r.second > out.back().second) {
            out.back().second = r.second;
        }
    }
    return out;
}

std::vector<std::pair<size_t, size_t>> sample_ranges(const Metadata& meta,
                                                      int bit_depth,
                                                      size_t wave_size) {
    std::vector<std::pair<size_t, size_t>> ranges;
    for (const auto& rec : meta.records) {
        if (bit_depth == 8 && !rec.is_8bit()) {
            continue;
        }
        if (bit_depth == 16 && rec.is_8bit()) {
            continue;
        }
        const int64_t start_signed = rec.start_signed();
        if (start_signed < 0) {
            continue;
        }
        size_t start = static_cast<size_t>(start_signed);
        size_t end = rec.end();
        if (start > end || start >= wave_size) {
            continue;
        }
        end = std::min(end, wave_size);
        if (end > start) {
            ranges.emplace_back(start, end);
        }
    }
    return union_ranges(std::move(ranges));
}

std::vector<uint8_t> xor_ranges(std::vector<uint8_t> data,
                                const std::vector<std::pair<size_t, size_t>>& ranges,
                                uint8_t value) {
    for (const auto& [start, end] : ranges) {
        for (size_t i = start; i < end; ++i) {
            data[i] ^= value;
        }
    }
    return data;
}

double pcm_smoothness(const std::vector<uint8_t>& data, const Metadata& meta) {
    double best = 1e9;
    for (int depth : {8, 16}) {
        auto ranges = sample_ranges(meta, depth, data.size());
        std::vector<int> values;
        for (const auto& [start, end] : ranges) {
            size_t take = std::min<size_t>(end - start, 4096);
            if (depth == 8) {
                for (size_t i = 0; i < take; ++i) {
                    int v = data[start + i];
                    values.push_back(v >= 128 ? v - 256 : v);
                }
            } else {
                take &= ~size_t{1};
                for (size_t i = 0; i + 1 < take; i += 2) {
                    int16_t v = static_cast<int16_t>(
                        static_cast<uint16_t>(data[start + i]) |
                        (static_cast<uint16_t>(data[start + i + 1]) << 8));
                    values.push_back(v >> 8);
                }
            }
            if (values.size() > 200000) {
                break;
            }
        }
        if (values.size() >= 2) {
            long long diff = 0;
            for (size_t i = 1; i < values.size(); ++i) {
                diff += std::abs(values[i] - values[i - 1]);
            }
            best = std::min(best, static_cast<double>(diff) /
                                      static_cast<double>(values.size() - 1));
        }
    }
    return best;
}

}  // namespace

Metadata Metadata::parse(const std::vector<uint8_t>& data) {
    if (data.size() < 0x64) {
        throw std::runtime_error("metadata file shorter than 100-byte header");
    }
    Metadata meta;
    meta.bytes = data;
    meta.magic = c_string(data.data(), 16);
    meta.wave_name = c_string(data.data() + 0x10, 16);

    size_t offset = 0x64;
    for (size_t i = 0; i < 17; ++i) {
        meta.section_sizes[i] = le32(data.data() + 0x20 + i * 4);
        meta.section_offsets[i] = offset;
        offset += meta.section_sizes[i];
    }
    if (offset > data.size()) {
        throw std::runtime_error("metadata section table extends past end of file");
    }

    const size_t sec16 = meta.section_offsets[16];
    const size_t sec16_size = meta.section_sizes[16];
    if (sec16 > data.size() || sec16 + sec16_size > data.size()) {
        throw std::runtime_error("section 16 extends past end of metadata");
    }
    const size_t count = sec16_size / 16;
    meta.records.reserve(count);
    for (size_t i = 0; i < count; ++i) {
        const uint8_t* r = data.data() + sec16 + i * 16;
        SampleRecord rec;
        rec.flags0 = r[0];
        rec.base_key_candidate = r[1];
        rec.tone_candidate = r[2];
        rec.a_before = be24(r + 3);
        rec.b_after = be24(r + 6);
        rec.anchor = be24(r + 9);
        rec.flags12 = r[12];
        rec.byte13 = r[13];
        rec.key_low = r[14];
        rec.key_high = r[15] & 0x7F;
        meta.records.push_back(rec);
    }
    return meta;
}

std::vector<uint8_t> stage1_decrypt(const std::vector<uint8_t>& encrypted) {
    std::vector<uint8_t> out(encrypted.size());
    uint8_t key = 0x5D;
    for (size_t i = 0; i < encrypted.size(); ++i) {
        uint8_t t = static_cast<uint8_t>(encrypted[i] ^ key ^ static_cast<uint8_t>(i));
        key = static_cast<uint8_t>(~key);
        out[i] = static_cast<uint8_t>(((t << 4) | (t >> 4)) ^ 0x5C);
    }
    return out;
}

std::vector<uint8_t> stage1_inverse(const std::vector<uint8_t>& stage1) {
    std::vector<uint8_t> out(stage1.size());
    uint8_t key = 0x5D;
    for (size_t i = 0; i < stage1.size(); ++i) {
        uint8_t v = static_cast<uint8_t>(stage1[i] ^ 0x5C);
        uint8_t t = static_cast<uint8_t>((v << 4) | (v >> 4));
        out[i] = static_cast<uint8_t>(t ^ key ^ static_cast<uint8_t>(i));
        key = static_cast<uint8_t>(~key);
    }
    return out;
}

std::vector<uint8_t> decode_plain_from_stage1(const Metadata& meta,
                                              const std::vector<uint8_t>& stage1) {
    // The engine converts both 8-bit and 16-bit stage-1 sample bytes to signed
    // PCM by XORing every byte with 0xDC (16-bit: ((word^0x5CDC)-0x8000)).
    return xor_ranges(stage1, sample_ranges(meta, 0, stage1.size()), 0xDC);
}

std::vector<uint8_t> decode_encrypted_wave(const Metadata& meta,
                                           const std::vector<uint8_t>& encrypted) {
    return decode_plain_from_stage1(meta, stage1_decrypt(encrypted));
}

DecodedWave decode_wave(const Metadata& meta, const std::vector<uint8_t>& input,
                        const std::string& format) {
    if (format == "plain") {
        return {input, "plain"};
    }
    if (format == "stage1") {
        return {decode_plain_from_stage1(meta, input), "stage1"};
    }
    if (format == "encrypted") {
        return {decode_encrypted_wave(meta, input), "encrypted"};
    }
    if (format != "auto") {
        throw std::runtime_error("unknown format: " + format);
    }

    struct Candidate {
        std::string name;
        std::vector<uint8_t> data;
        double score;
    };
    std::vector<Candidate> candidates;
    candidates.push_back({"plain", input, pcm_smoothness(input, meta)});
    auto stage1 = decode_plain_from_stage1(meta, input);
    candidates.push_back({"stage1", stage1, pcm_smoothness(stage1, meta)});
    auto enc = decode_encrypted_wave(meta, input);
    candidates.push_back({"encrypted", enc, pcm_smoothness(enc, meta)});
    auto best = std::min_element(
        candidates.begin(), candidates.end(),
        [](const Candidate& a, const Candidate& b) { return a.score < b.score; });
    return {best->data, best->name};
}

std::vector<uint8_t> decode_sxgmasys(const std::vector<uint8_t>& data) {
    if (data.size() < 108) {
        throw std::runtime_error("sxgmasys.tbl must be 108 bytes");
    }
    std::vector<uint8_t> out = data;
    uint8_t key = (out[16 + 44] & 0x10) ? 0xEB : 0xAC;
    const int rot = key == 0xEB ? 5 : 1;
    for (size_t i = 0; i < 92; ++i) {
        out[16 + i] ^= key;
    }
    const uint8_t saved44 = out[16 + 44];
    for (size_t i = 0; i < 92; ++i) {
        uint8_t x = out[16 + i];
        out[16 + i] = static_cast<uint8_t>((x >> rot) | (x << (8 - rot)));
    }
    out[16 + 44] = saved44;
    return out;
}

std::vector<uint8_t> read_file(const std::string& path) {
    std::ifstream in(path, std::ios::binary);
    if (!in) {
        throw std::runtime_error("cannot open input file: " + path);
    }
    in.seekg(0, std::ios::end);
    const auto size = in.tellg();
    if (size < 0) {
        throw std::runtime_error("cannot determine file size: " + path);
    }
    in.seekg(0, std::ios::beg);
    std::vector<uint8_t> data(static_cast<size_t>(size));
    if (!data.empty()) {
        in.read(reinterpret_cast<char*>(data.data()), static_cast<std::streamsize>(data.size()));
        if (!in) {
            throw std::runtime_error("failed to read file: " + path);
        }
    }
    return data;
}

void write_file(const std::string& path, const std::vector<uint8_t>& data) {
    std::ofstream out(path, std::ios::binary);
    if (!out) {
        throw std::runtime_error("cannot open output file: " + path);
    }
    if (!data.empty()) {
        out.write(reinterpret_cast<const char*>(data.data()),
                  static_cast<std::streamsize>(data.size()));
    }
    if (!out) {
        throw std::runtime_error("failed to write file: " + path);
    }
}

std::string hex_u32(uint32_t value) {
    std::ostringstream ss;
    ss << "0x" << std::hex << std::uppercase << std::setw(8) << std::setfill('0') << value;
    return ss.str();
}

}  // namespace sxg
