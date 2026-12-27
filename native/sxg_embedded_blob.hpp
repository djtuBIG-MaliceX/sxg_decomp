// Minimal portable DEFLATE (zlib wrapper) decompressor for embedded tables.
#pragma once

#include <cstddef>
#include <cstdint>
#include <cstring>

namespace sxg::embedded_blob {

class BitReader {
public:
    BitReader(const uint8_t* data, size_t size)
        : data_(data), size_(size), byte_(0), bits_(0), value_(0) {}
    bool ensure(int count) {
        while (bits_ < count) {
            if (byte_ >= size_) return false;
            value_ |= static_cast<uint32_t>(data_[byte_++]) << bits_;
            bits_ += 8;
        }
        return true;
    }
    int get(int count) {
        if (count == 0) return 0;
        if (!ensure(count)) return -1;
        const int result = static_cast<int>(value_ & ((1u << count) - 1u));
        value_ >>= count;
        bits_ -= count;
        return result;
    }
    void align() {
        value_ = 0;
        bits_ = 0;
    }
private:
    const uint8_t* data_;
    size_t size_;
    size_t byte_;
    int bits_;
    uint32_t value_;
};

struct Huffman {
    uint16_t count[16]{};
    uint16_t symbol[320]{};
    int max_bits = 0;
};

inline bool build_huffman(Huffman& h, const uint8_t* lengths, int count) {
    std::memset(h.count, 0, sizeof(h.count));
    h.max_bits = 0;
    for (int i = 0; i < count; ++i) {
        if (lengths[i] > 15) return false;
        ++h.count[lengths[i]];
        if (lengths[i] > h.max_bits) h.max_bits = lengths[i];
    }
    int total = 0;
    for (int len = 1; len <= 15; ++len) {
        total += h.count[len] * (1 << (15 - len));
    }
    if (total > (1 << 15)) return false;
    int offsets[16]{};
    int sum = 0;
    for (int len = 1; len <= 15; ++len) {
        offsets[len] = sum;
        sum += h.count[len];
    }
    for (int i = 0; i < count; ++i) {
        const int len = lengths[i];
        if (len != 0) {
            h.symbol[offsets[len]++] = static_cast<uint16_t>(i);
        }
    }
    return true;
}

inline int decode_huffman(BitReader& br, const Huffman& h) {
    int code = 0;
    int first = 0;
    int index = 0;
    for (int len = 1; len <= h.max_bits; ++len) {
        const int bit = br.get(1);
        if (bit < 0) return -1;
        code |= bit;
        const int count = h.count[len];
        if (code - first < count) {
            return h.symbol[index + (code - first)];
        }
        index += count;
        first = (first + count) << 1;
        code <<= 1;
    }
    return -1;
}

inline bool inflate_zlib(const uint8_t* src, size_t src_size,
                         uint8_t* dst, size_t dst_size) {
    if (src_size < 6) return false;
    const uint8_t cmf = src[0];
    const uint8_t flg = src[1];
    if ((cmf & 0x0F) != 8) return false;
    if (((static_cast<uint32_t>(cmf) << 8) + flg) % 31u != 0u) return false;
    if ((flg & 0x20) != 0) return false;  // preset dictionary unsupported
    BitReader br(src + 2, src_size - 2);

    const uint16_t length_base[29] = {
        3, 4, 5, 6, 7, 8, 9, 10, 11, 13, 15, 17, 19, 23, 27, 31, 35, 43,
        51, 59, 67, 83, 99, 115, 131, 163, 195, 227, 258};
    const uint8_t length_extra[29] = {
        0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 2, 2, 2, 2, 3, 3, 3, 3,
        4, 4, 4, 4, 5, 5, 5, 5, 0};
    const uint16_t dist_base[30] = {
        1, 2, 3, 4, 5, 7, 9, 13, 17, 25, 33, 49, 65, 97, 129, 193, 257,
        385, 513, 769, 1025, 1537, 2049, 3073, 4097, 6145, 8193, 12289,
        16385, 24577};
    const uint8_t dist_extra[30] = {
        0, 0, 0, 0, 1, 1, 2, 2, 3, 3, 4, 4, 5, 5, 6, 6, 7, 7, 8, 8,
        9, 9, 10, 10, 11, 11, 12, 12, 13, 13};

    size_t written = 0;
    int final_block = 0;
    while (!final_block) {
        final_block = br.get(1);
        const int type = br.get(2);
        if (final_block < 0 || type < 0) return false;
        if (type == 0) {
            br.align();
            const int len = br.get(16);
            const int nlen = br.get(16);
            if (len < 0 || nlen < 0 || ((len ^ 0xFFFF) != nlen)) return false;
            if (written + static_cast<size_t>(len) > dst_size) return false;
            for (int i = 0; i < len; ++i) {
                const int b = br.get(8);
                if (b < 0) return false;
                dst[written++] = static_cast<uint8_t>(b);
            }
            continue;
        }
        if (type != 1 && type != 2) return false;
        Huffman lit, dist;
        if (type == 1) {
            uint8_t lit_lengths[288];
            uint8_t dist_lengths[32];
            for (int i = 0; i <= 143; ++i) lit_lengths[i] = 8;
            for (int i = 144; i <= 255; ++i) lit_lengths[i] = 9;
            for (int i = 256; i <= 279; ++i) lit_lengths[i] = 7;
            for (int i = 280; i <= 287; ++i) lit_lengths[i] = 8;
            for (int i = 0; i < 32; ++i) dist_lengths[i] = 5;
            if (!build_huffman(lit, lit_lengths, 288) ||
                !build_huffman(dist, dist_lengths, 32)) return false;
        } else {
            static constexpr uint8_t order[19] = {
                16, 17, 18, 0, 8, 7, 9, 6, 10, 5, 11, 4, 12, 3, 13, 2, 14, 1, 15};
            const int hlit = br.get(5);
            const int hdist = br.get(5);
            const int hclen = br.get(4);
            if (hlit < 0 || hdist < 0 || hclen < 0) return false;
            const int lit_count = hlit + 257;
            const int dist_count = hdist + 1;
            if (lit_count > 286 || dist_count > 30) return false;
            uint8_t code_lengths[19]{};
            for (int i = 0; i < hclen + 4; ++i) {
                const int v = br.get(3);
                if (v < 0) return false;
                code_lengths[order[i]] = static_cast<uint8_t>(v);
            }
            Huffman code;
            if (!build_huffman(code, code_lengths, 19)) return false;
            uint8_t lengths[320]{};
            int index = 0;
            const int total = lit_count + dist_count;
            while (index < total) {
                const int sym = decode_huffman(br, code);
                if (sym < 0) return false;
                if (sym < 16) {
                    lengths[index++] = static_cast<uint8_t>(sym);
                } else {
                    int repeat = 0;
                    uint8_t value = 0;
                    if (sym == 16) {
                        if (index == 0) return false;
                        value = lengths[index - 1];
                        const int extra = br.get(2);
                        if (extra < 0) return false;
                        repeat = 3 + extra;
                    } else if (sym == 17) {
                        const int extra = br.get(3);
                        if (extra < 0) return false;
                        repeat = 3 + extra;
                    } else if (sym == 18) {
                        const int extra = br.get(7);
                        if (extra < 0) return false;
                        repeat = 11 + extra;
                    } else {
                        return false;
                    }
                    if (index + repeat > total) return false;
                    while (repeat-- > 0) lengths[index++] = value;
                }
            }
            if (!build_huffman(lit, lengths, lit_count) ||
                !build_huffman(dist, lengths + lit_count, dist_count)) return false;
        }
        for (;;) {
            const int sym = decode_huffman(br, lit);
            if (sym < 0) return false;
            if (sym < 256) {
                if (written >= dst_size) return false;
                dst[written++] = static_cast<uint8_t>(sym);
                continue;
            }
            if (sym == 256) break;
            if (sym > 285) return false;
            const int lidx = sym - 257;
            int length = length_base[lidx];
            const int lextra = br.get(length_extra[lidx]);
            if (lextra < 0) return false;
            length += lextra;
            const int dsym = decode_huffman(br, dist);
            if (dsym < 0 || dsym >= 30) return false;
            int distance = dist_base[dsym];
            const int dextra = br.get(dist_extra[dsym]);
            if (dextra < 0) return false;
            distance += dextra;
            if (static_cast<size_t>(distance) > written) return false;
            if (written + static_cast<size_t>(length) > dst_size) return false;
            for (int i = 0; i < length; ++i) {
                dst[written] = dst[written - static_cast<size_t>(distance)];
                ++written;
            }
        }
    }
    return written == dst_size;
}

}  // namespace sxg::embedded_blob
