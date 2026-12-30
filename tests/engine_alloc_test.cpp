#include <catch2/catch_test_macros.hpp>

#include "sxg_embedded_tables.hpp"
#include "sxg_engine.hpp"
#include "sxg_rom.hpp"
#include "sxg_tables.hpp"
#include "sxg_voice.hpp"
#include "sxg_voice_param.hpp"
#include "sxg_wave_bank.hpp"

#include <algorithm>
#include <array>
#include <cstdint>
#include <cstring>
#include <filesystem>
#include <memory>
#include <numeric>
#include <vector>

namespace {

void put_le32(std::vector<uint8_t>& data, size_t offset, uint32_t value) {
    data[offset] = static_cast<uint8_t>(value & 0xFF);
    data[offset + 1] = static_cast<uint8_t>((value >> 8) & 0xFF);
    data[offset + 2] = static_cast<uint8_t>((value >> 16) & 0xFF);
    data[offset + 3] = static_cast<uint8_t>((value >> 24) & 0xFF);
}

void put_be16(uint8_t* p, uint32_t value) {
    p[0] = static_cast<uint8_t>((value >> 8) & 0xFF);
    p[1] = static_cast<uint8_t>(value & 0xFF);
}

void put_be24(uint8_t* p, uint32_t value) {
    p[0] = static_cast<uint8_t>((value >> 16) & 0xFF);
    p[1] = static_cast<uint8_t>((value >> 8) & 0xFF);
    p[2] = static_cast<uint8_t>(value & 0xFF);
}

void put_be32(uint8_t* p, uint32_t value) {
    p[0] = static_cast<uint8_t>((value >> 24) & 0xFF);
    p[1] = static_cast<uint8_t>((value >> 16) & 0xFF);
    p[2] = static_cast<uint8_t>((value >> 8) & 0xFF);
    p[3] = static_cast<uint8_t>(value & 0xFF);
}

void init_test_element(uint8_t* elem, int stride, uint16_t wave_index,
                       uint8_t trim_hi, uint8_t trim_lo) {
    elem[0] = static_cast<uint8_t>(wave_index & 0xFF);
    if (stride >= 79) {
        elem[0x4E] = static_cast<uint8_t>((wave_index >> 8) & 0xFF);
    }
    elem[1] = 0;
    elem[2] = 127;
    elem[3] = 1;
    elem[4] = 127;
    elem[13] = 64;
    elem[14] = 64;
    elem[15] = 0;
    elem[16] = 60;
    elem[33] = 127;
    elem[42] = elem[43] = elem[44] = 64;
    elem[45] = 60;
    for (int i = 46; i <= 54; ++i) elem[i] = 64;
    elem[55] = 127;
    elem[65] = 7;
    elem[69] = 127;
    elem[70] = 127;
    elem[73] = 127;
    elem[74] = 127;
    elem[75] = trim_hi;
    elem[76] = trim_lo;
    elem[77] = 64;
}

std::vector<uint8_t> make_variant_layout_metadata(sxg::RomLayout layout) {
    const bool wide =
        layout == sxg::RomLayout::TyRus || layout == sxg::RomLayout::Vampire;
    const bool table32 = layout == sxg::RomLayout::TyRus ||
                         layout == sxg::RomLayout::Vampire;
    const int stride = wide ? 79 : 78;
    std::array<uint32_t, 17> sizes{};
    sizes[8] = 128;  // XG bank MSB map
    sizes[9] = 128;  // XG bank LSB map
    sizes[12] = table32 ? 512u : 256u;
    sizes[13] = static_cast<uint32_t>(16 + 2 + 2 * stride + 16);
    sizes[15] = table32 ? 32768u * 4u : 256u * 2u;
    sizes[16] = 3 * 16;
    std::vector<uint8_t> data(0x64, 0);
    switch (layout) {
        case sxg::RomLayout::Sxg2018Ru:
            std::memcpy(data.data(), "S-YXG2018RU", 11);
            break;
        case sxg::RomLayout::TyRus:
            std::memcpy(data.data(), "TyRUS v2.000", 12);
            break;
        case sxg::RomLayout::Vampire:
            std::memcpy(data.data(), "Vampire Synth", 13);
            break;
        case sxg::RomLayout::Ymf724:
            std::memcpy(data.data(), "YmF-724m 44100", 14);
            break;
        default:
            break;
    }
    size_t offset = 0x64;
    std::array<size_t, 17> offsets{};
    for (size_t i = 0; i < 17; ++i) {
        offsets[i] = offset;
        put_le32(data, 0x20 + i * 4, sizes[i]);
        offset += sizes[i];
    }
    data.resize(offset, 0);
    std::fill(data.begin() + offsets[8],
              data.begin() + offsets[8] + sizes[8], 0xFF);
    data[offsets[8]] = 1;  // XG MSB 0 -> LSB map
    std::fill(data.begin() + offsets[9],
              data.begin() + offsets[9] + sizes[9], 0xFF);
    data[offsets[9]] = 0;  // LSB 0 -> row 0
    if (table32) {
        put_le32(data, offsets[12], 16);
    } else {
        data[offsets[12]] = 8;  // 16-bit selector * 2 = byte offset 16
        data[offsets[12] + 1] = 0;
    }
    uint8_t* pre = data.data() + offsets[13] + 16;
    pre[0] = 99;
    pre[1] = layout == sxg::RomLayout::Vampire ? 2 : 3;
    uint8_t* e0 = pre + 2;
    uint8_t* e1 = e0 + stride;
    if (layout == sxg::RomLayout::Sxg2018Ru ||
        layout == sxg::RomLayout::Ymf724) {
        init_test_element(e0, stride, 0, 1, 2);
        init_test_element(e1, stride, 1, 0, 0);
    } else if (layout == sxg::RomLayout::TyRus) {
        init_test_element(e0, stride, 261, 1, 2);
        init_test_element(e1, stride, 6, 0, 0);
    } else if (layout == sxg::RomLayout::Vampire) {
        init_test_element(e0, stride, 1, 0, 0);
        init_test_element(e1, stride, 2, 0, 0);
    }
    if (table32) {
        auto set_entry = [&](size_t index, uint32_t value) {
            put_le32(data, offsets[15] + index * 4, value);
        };
        if (layout == sxg::RomLayout::TyRus) {
            set_entry(261, 16);  // record 1
            set_entry(6, 32);    // record 2
            set_entry(5, 0);     // unused; proves high byte is used
        } else {
            set_entry(1, 16);
            set_entry(2, 32);
        }
    } else {
        data[offsets[15]] = 0;
        data[offsets[15] + 1] = 0;    // wave 0 -> record 0 chain
        data[offsets[15] + 2] = 32;
        data[offsets[15] + 3] = 0;    // wave 1 -> record 2
    }
    for (size_t i = 0; i < 3; ++i) {
        uint8_t* rec = data.data() + offsets[16] + i * 16;
        rec[1] = 60;
        rec[2] = 0;
        put_be24(rec + 3, 2);
        put_be24(rec + 6, 4);
        put_be32(rec + 9, static_cast<uint32_t>(32 * (i + 1)));
        rec[13] = 0;
        rec[14] = static_cast<uint8_t>(i == 0 ? 0 : (i == 1 ? 26 : 60));
        rec[15] = static_cast<uint8_t>(i == 0 ? 25 : (i == 1 ? 59 : 127));
    }
    return data;
}

std::vector<uint8_t> make_vampire_placeholder_metadata() {
    constexpr int stride = 79;
    constexpr size_t block_bytes = 16 + 2 + 2 * stride;
    constexpr size_t blocks = 5;
    std::array<uint32_t, 17> sizes{};
    sizes[8] = 128;   // XG bank MSB map
    sizes[9] = 128;   // XG bank LSB map
    sizes[12] = 2 * 128 * 4;
    sizes[13] = static_cast<uint32_t>(blocks * block_bytes);
    sizes[15] = 3 * 4;
    sizes[16] = 3 * 16;
    std::vector<uint8_t> data(0x64, 0);
    std::memcpy(data.data(), "Vampire Synth", 13);
    size_t offset = 0x64;
    std::array<size_t, 17> offsets{};
    for (size_t i = 0; i < 17; ++i) {
        offsets[i] = offset;
        put_le32(data, 0x20 + i * 4, sizes[i]);
        offset += sizes[i];
    }
    data.resize(offset, 0);
    std::fill(data.begin() + offsets[8],
              data.begin() + offsets[8] + sizes[8], 0xFF);
    data[offsets[8]] = 1;  // XG MSB 0 -> LSB map
    data[offsets[9]] = 0;  // LSB 0 -> capital row 0
    data[offsets[9] + 64] = 1;  // LSB 64 -> variation row 1
    auto set_entry = [&](size_t row, size_t program, size_t block) {
        put_le32(data, offsets[12] + (row * 128 + program) * 4,
                 static_cast<uint32_t>(16 + block * block_bytes));
    };
    set_entry(0, 5, 0);   // capital program 5
    set_entry(1, 5, 1);   // "005 = Grand Pno " placeholder
    set_entry(0, 8, 2);   // capital program 8
    set_entry(1, 8, 3);   // "008 = Empty     " placeholder
    set_entry(1, 7, 4);   // real variation program 7
    auto write_name = [&](size_t block, const char* name) {
        std::memcpy(data.data() + offsets[13] + block * block_bytes, name, 16);
    };
    write_name(0, "Base Clean Patch");
    write_name(1, "005 = Grand Pno ");
    write_name(2, "Base Synth Patch");
    write_name(3, "008 = Empty     ");
    write_name(4, "007 = Real Patch");
    for (size_t block = 0; block < blocks; ++block) {
        uint8_t* pre = data.data() + offsets[13] + 16 + block * block_bytes;
        pre[0] = 99;
        pre[1] = 2;
        init_test_element(pre + 2, stride, 1, 0, 0);
        init_test_element(pre + 2 + stride, stride, 2, 0, 0);
    }
    put_le32(data, offsets[15] + 4, 16);
    put_le32(data, offsets[15] + 8, 32);
    for (size_t i = 0; i < 3; ++i) {
        uint8_t* rec = data.data() + offsets[16] + i * 16;
        rec[1] = 60;
        put_be24(rec + 3, 2);
        put_be24(rec + 6, 4);
        put_be32(rec + 9, static_cast<uint32_t>(32 * (i + 1)));
        rec[13] = 0;
        rec[14] = 0;
        rec[15] = 127;
    }
    return data;
}

std::vector<uint8_t> make_tyrus_placeholder_metadata() {
    constexpr int stride = 79;
    constexpr size_t block_bytes = 16 + 2 + 2 * stride;
    constexpr size_t blocks = 6;
    std::array<uint32_t, 17> sizes{};
    sizes[8] = 128;   // XG bank MSB map
    sizes[9] = 128;   // XG bank LSB map
    sizes[12] = 2 * 128 * 4;
    sizes[13] = static_cast<uint32_t>(blocks * block_bytes);
    sizes[15] = 3 * 4;
    sizes[16] = 3 * 16;
    std::vector<uint8_t> data(0x64, 0);
    std::memcpy(data.data(), "TyRUS v2.000", 12);
    size_t offset = 0x64;
    std::array<size_t, 17> offsets{};
    for (size_t i = 0; i < 17; ++i) {
        offsets[i] = offset;
        put_le32(data, 0x20 + i * 4, sizes[i]);
        offset += sizes[i];
    }
    data.resize(offset, 0);
    std::fill(data.begin() + offsets[8],
              data.begin() + offsets[8] + sizes[8], 0xFF);
    data[offsets[8]] = 1;  // XG MSB 0 -> LSB map
    std::fill(data.begin() + offsets[9],
              data.begin() + offsets[9] + sizes[9], 0xFF);
    data[offsets[9]] = 0;      // LSB 0 -> capital row 0
    data[offsets[9] + 1] = 1;  // LSB 1 -> variation row 1
    auto set_entry = [&](size_t row, size_t program, size_t block) {
        put_le32(data, offsets[12] + (row * 128 + program) * 4,
                 static_cast<uint32_t>(16 + block * block_bytes));
    };
    set_entry(0, 48, 0);  // capital Strings 1 (MIDI PC 49)
    set_entry(1, 48, 1);  // FREE placeholder
    set_entry(0, 68, 2);  // capital Oboe (MIDI PC 69)
    set_entry(1, 68, 3);  // FREE placeholder
    set_entry(1, 5, 4);   // real variation program 5
    set_entry(1, 88, 5);  // real name ending in "FREE" but not exact
    auto write_name = [&](size_t block, const char* name) {
        std::memcpy(data.data() + offsets[13] + block * block_bytes, name, 16);
    };
    write_name(0, "Base Strings 1  ");
    write_name(1, "      FREE      ");
    write_name(2, "Base Oboe       ");
    write_name(3, "      FREE      ");
    write_name(4, "005 = Real Var  ");
    write_name(5, "\xD2\xE8\xF8\xE8\xED\xE0" "FREE      ");
    for (size_t block = 0; block < blocks; ++block) {
        uint8_t* pre = data.data() + offsets[13] + 16 + block * block_bytes;
        pre[0] = 99;
        pre[1] = 2;
        init_test_element(pre + 2, stride, 1, 0, 0);
        init_test_element(pre + 2 + stride, stride, 2, 0, 0);
    }
    put_le32(data, offsets[15] + 4, 16);
    put_le32(data, offsets[15] + 8, 32);
    for (size_t i = 0; i < 3; ++i) {
        uint8_t* rec = data.data() + offsets[16] + i * 16;
        rec[1] = 60;
        put_be24(rec + 3, 2);
        put_be24(rec + 6, 4);
        put_be32(rec + 9, static_cast<uint32_t>(32 * (i + 1)));
        rec[13] = 0;
        rec[14] = 0;
        rec[15] = 127;
    }
    return data;
}

std::vector<uint8_t> make_map2_metadata(bool default_basic) {
    std::array<uint32_t, 17> sizes{};
    sizes[1] = 128;  // XG drum map (bank 127)
    sizes[8] = 128;  // XG bank MSB map
    sizes[9] = 128;  // XG bank LSB map
    sizes[12] = 2 * 128 * 4;
    sizes[13] = 2 * (2 + 78);  // two one-element pre-voices
    sizes[15] = 3 * 4;
    sizes[16] = 3 * 16;
    std::vector<uint8_t> data(0x64, 0);
    std::memcpy(data.data(), "SXG MU1000", 10);
    size_t offset = 0x64;
    std::array<size_t, 17> offsets{};
    for (size_t i = 0; i < 17; ++i) {
        offsets[i] = offset;
        put_le32(data, 0x20 + i * 4, sizes[i]);
        offset += sizes[i];
    }
    data.resize(offset, 0);
    std::fill(data.begin() + offsets[8],
              data.begin() + offsets[8] + sizes[8], 0xFF);
    data[offsets[8]] = 1;  // XG MSB 0 -> LSB map
    std::fill(data.begin() + offsets[9],
              data.begin() + offsets[9] + sizes[9], 0xFF);
    data[offsets[9]] = 0;  // native LSB 0 -> row 0
    data[offsets[1]] = 0;  // native drum program 0 -> block 0
    put_le32(data, offsets[12] + 0 * 128 * 4, 0);
    put_le32(data, offsets[12] + 1 * 128 * 4, 80);
    for (int i = 0; i < 2; ++i) {
        uint8_t* pre = data.data() + offsets[13] + i * 80;
        pre[0] = 99;
        pre[1] = 1;
        uint8_t* elem = pre + 2;
        init_test_element(elem, 78, static_cast<uint16_t>(i), 0, 0);
        elem[65] = 7;
    }
    put_le32(data, offsets[15] + 0, 16);  // wave 0 -> record 1
    put_le32(data, offsets[15] + 4, 32);  // wave 1 -> record 2
    for (size_t i = 0; i < 3; ++i) {
        uint8_t* rec = data.data() + offsets[16] + i * 16;
        rec[1] = 60;
        put_be24(rec + 3, 2);
        put_be24(rec + 6, 4);
        put_be32(rec + 9, static_cast<uint32_t>(0x100 * (i + 1)));
        rec[13] = 0;
        rec[14] = 0;
        rec[15] = 127;
    }
    const size_t table_end = offset;
    data.resize(table_end + 0x408 + 128, 0);
    std::memcpy(data.data() + table_end, "MAP2", 4);
    data[table_end + 4] = default_basic ? 1 : 0;
    data[table_end + 5] = 1;  // MSB 48/LSB row present
    // Basic bank map: section 8 row 0 -> LSB map (1), section 9 row 0 -> row 1.
    data[table_end + 0x208 + (8 - 7) * 128 + 0] = 1;
    data[table_end + 0x208 + (9 - 7) * 128 + 0] = 1;
    // Basic drum map: section 1 program 0 -> kit block 1.
    data[table_end + 8 + 1 * 128 + 0] = 1;
    return data;
}

std::vector<uint8_t> make_native_drum_metadata(uint8_t receive_note_off = 0,
                                                uint32_t b_after = 0) {
    std::array<uint32_t, 17> sizes{};
    sizes[1] = 128;  // XG drum program map (bank 127)
    sizes[4] = 256;  // kit block 0 (note -> descriptor offset)
    sizes[5] = 30;   // drum descriptor
    std::vector<uint8_t> data(0x64, 0);
    std::memcpy(data.data(), "S-YXG50", 7);
    size_t offset = 0x64;
    std::array<size_t, 17> offsets{};
    for (size_t i = 0; i < 17; ++i) {
        offsets[i] = offset;
        put_le32(data, 0x20 + i * 4, sizes[i]);
        offset += sizes[i];
    }
    data.resize(offset, 0);
    data[offsets[1] + 0] = 0;  // program 0 -> kit block 0
    // Kit block 0 note 60 uses descriptor offset 0.
    data[offsets[4] + 60 * 2] = 0;
    data[offsets[4] + 60 * 2 + 1] = 0;
    uint8_t* desc = data.data() + offsets[5];
    desc[1] = 60;    // base key candidate
    desc[9] = receive_note_off;  // voice receive-Note-Off flag
    desc[14] = 100;  // release rate index
    desc[15] = 1;    // nonzero delayed decay
    desc[18] = 60;   // root key
    desc[19] = 0;
    desc[20] = 2;    // a_before = 2 frames
    desc[21] = static_cast<uint8_t>((b_after >> 16) & 0xFF);
    desc[22] = static_cast<uint8_t>((b_after >> 8) & 0xFF);
    desc[23] = static_cast<uint8_t>(b_after & 0xFF);
    desc[24] = 0;
    desc[25] = 0;
    desc[26] = 16;   // anchor = 16 bytes
    desc[27] = 0;    // 16-bit sample
    desc[28] = 0;
    desc[29] = 0;
    return data;
}

std::vector<uint8_t> make_native_big_ext_drum_metadata(uint8_t level,
                                                       uint16_t ext_index = 0) {
    std::array<uint32_t, 17> sizes{};
    sizes[1] = 128;      // XG drum program map (bank 127)
    sizes[4] = 256;      // kit block 0 (note -> descriptor offset)
    sizes[5] = 30;       // big-layout drum descriptor
    sizes[6] = static_cast<uint32_t>((ext_index + 1) * 4);
    sizes[13] = static_cast<uint32_t>((ext_index + 1) * 80);
    sizes[15] = 4;       // 32-bit wavedata selector 0
    sizes[16] = 16;      // sample record 0
    std::vector<uint8_t> data(0x64, 0);
    std::memcpy(data.data(), "SXG MU1000", 10);
    size_t offset = 0x64;
    std::array<size_t, 17> offsets{};
    for (size_t i = 0; i < 17; ++i) {
        offsets[i] = offset;
        put_le32(data, 0x20 + i * 4, sizes[i]);
        offset += sizes[i];
    }
    data.resize(offset, 0);
    data[offsets[1]] = 0;  // program 0 -> kit block 0
    std::fill(data.begin() + offsets[4], data.begin() + offsets[4] + 256,
              0xFF);
    data[offsets[4] + 60 * 2] = 0;  // note 60 -> descriptor 0
    data[offsets[4] + 60 * 2 + 1] = 0;
    uint8_t* desc = data.data() + offsets[5];
    desc[0] = 60;
    desc[1] = 60;
    desc[2] = level;  // per-key drum descriptor volume byte
    desc[10] = 60;    // big-layout root key
    desc[13] = 60;    // attack (not used by ext voices)
    desc[14] = 80;
    desc[15] = 40;
    desc[16] = static_cast<uint8_t>(ext_index & 0xFF);
    desc[17] = static_cast<uint8_t>((ext_index >> 8) & 0xFF);
    for (uint32_t i = 0; i <= ext_index; ++i) {
        put_le32(data, offsets[6] + i * 4, i * 80);
    }
    uint8_t* pre = data.data() + offsets[13];
    pre[0] = 99;  // pre-voice id scales element volume
    pre[1] = 1;   // one element
    uint8_t* elem = pre + 2;
    elem[0] = 0;    // wave slot
    elem[1] = 0;    // key low
    elem[2] = 127;  // key high
    elem[3] = 0;    // velocity low
    elem[4] = 127;  // velocity high
    elem[7] = 0x20;
    elem[13] = 64;
    elem[14] = 0x40;
    elem[15] = 0;
    elem[16] = 0x40;
    elem[18] = 0x40;
    elem[19] = 0x40;
    elem[20] = 0x40;
    elem[21] = 0x3C;
    elem[22] = elem[23] = elem[24] = elem[25] = 0x3F;
    elem[26] = elem[27] = elem[28] = elem[29] = elem[30] = 0x40;
    elem[31] = 0;
    elem[32] = 0;
    elem[33] = 127;  // bright filter cutoff
    elem[34] = 0x18;
    elem[35] = 0x30;
    elem[36] = 0x48;
    elem[37] = 0x60;
    elem[38] = elem[39] = elem[40] = elem[41] = 0x40;
    elem[42] = 0x40;
    elem[43] = 0x40;
    elem[44] = 0x40;
    elem[45] = 0x3C;
    elem[46] = elem[47] = elem[48] = elem[49] = 0x3F;
    elem[50] = elem[51] = elem[52] = elem[53] = elem[54] = 0x40;
    elem[55] = 127;  // element volume
    elem[56] = 0x18;
    elem[57] = 0x30;
    elem[58] = 0x48;
    elem[59] = 0x60;
    elem[60] = elem[61] = elem[62] = elem[63] = 0x40;
    elem[64] = 1;    // drum velocity curve
    elem[65] = 7;
    elem[66] = 0x40;
    elem[67] = 0x3C;
    elem[68] = 0;
    elem[69] = 0;   // fast attack
    elem[70] = 40;  // decay 1
    elem[71] = 20;  // decay 2
    elem[72] = 0x28;
    elem[73] = 0x7D;
    elem[74] = 0;
    elem[77] = 0x40;
    if (ext_index > 0) {
        std::vector<uint8_t> first(data.begin() + offsets[13],
                                   data.begin() + offsets[13] + 80);
        for (uint32_t i = 1; i <= ext_index; ++i) {
            std::memcpy(data.data() + offsets[13] + i * 80, first.data(), 80);
            data[offsets[13] + i * 80] = static_cast<uint8_t>(99 + i);
        }
    }
    put_le32(data, offsets[15], 0);
    uint8_t* rec = data.data() + offsets[16];
    rec[1] = 60;
    rec[5] = 2;     // a_before = 2 frames
    rec[7] = 2;     // b_after = 0x200 = 512 frames
    rec[11] = 4;    // big-layout anchor = 1024 bytes (BE32)
    rec[13] = 0;   // 16-bit sample
    rec[14] = 0;
    rec[15] = 127;
    return data;
}

std::vector<uint8_t> make_native_melodic_split_metadata(
    uint8_t scale_index, uint8_t center, uint8_t transpose,
    uint8_t split_high = 63) {
    std::array<uint32_t, 17> sizes{};
    sizes[8] = 128;         // XG bank MSB map
    sizes[12] = 256;        // XG voice index
    sizes[13] = 2 + 78;     // pre-voice: header + one element
    sizes[15] = 2;          // sample selector
    sizes[16] = 32;         // two sample records
    size_t total = 0;
    for (uint32_t size : sizes) total += size;
    std::vector<uint8_t> data(0x64 + total, 0);
    std::memcpy(data.data(), "S-YXG50", 7);
    std::array<size_t, 17> offsets{};
    size_t offset = 0x64;
    for (size_t i = 0; i < 17; ++i) {
        offsets[i] = offset;
        put_le32(data, 0x20 + i * 4, sizes[i]);
        offset += sizes[i];
    }
    std::fill(data.begin() + offsets[8], data.begin() + offsets[8] + 128,
              0xFF);
    data[offsets[8]] = 0;  // bank MSB 0 -> row 0
    uint8_t* pre = data.data() + offsets[13];
    pre[0] = 99;
    pre[1] = 1;
    uint8_t* elem = pre + 2;
    elem[0] = 0;    // sample selector 0
    elem[1] = 0;    // key low
    elem[2] = 127;  // key high
    elem[3] = 0;    // velocity low
    elem[4] = 127;  // velocity high
    elem[13] = transpose;
    elem[14] = 64;
    elem[15] = scale_index;
    elem[16] = center;
    elem[55] = 127;
    for (int i = 56; i <= 63; ++i) elem[i] = 64;
    for (size_t i = 0; i < 2; ++i) {
        uint8_t* rec = data.data() + offsets[16] + i * 16;
        rec[1] = 60;  // base key candidate
        rec[2] = 0;   // tone
        rec[5] = 2;   // a_before = 2 samples
        rec[8] = 8;   // b_after = 8 samples
        rec[11] = static_cast<uint8_t>(i == 0 ? 32 : 64);  // anchor
        rec[12] = 0;  // 16-bit stored loop
        rec[14] = static_cast<uint8_t>(i == 0 ? 0 : split_high + 1);
        rec[15] = static_cast<uint8_t>(i == 0 ? split_high : 127);
    }
    return data;
}

std::vector<uint8_t> make_native_melodic_metadata(uint8_t release_byte = 0,
                                                  int pitch_center = 0,
                                                  uint8_t vibrato_depth = 0,
                                                  bool lsb_rows = false,
                                                  uint8_t element_delay = 0,
                                                  uint8_t element_fade = 0) {
    std::array<uint32_t, 17> sizes{};
    sizes[8] = 128;         // XG bank MSB map
    sizes[9] = lsb_rows ? 128 : 0;  // XG bank LSB map
    sizes[12] = lsb_rows ? 512 : 256;  // XG voice index (1 or 2 rows)
    sizes[13] = 2 + 78;     // pre-voice: header + one element
    sizes[15] = 2;          // sample selector
    sizes[16] = 16;         // sample record
    size_t total = 0;
    for (uint32_t size : sizes) total += size;
    std::vector<uint8_t> data(0x64 + total, 0);
    std::memcpy(data.data(), "S-YXG50", 7);
    std::array<size_t, 17> offsets{};
    size_t offset = 0x64;
    for (size_t i = 0; i < 17; ++i) {
        offsets[i] = offset;
        put_le32(data, 0x20 + i * 4, sizes[i]);
        offset += sizes[i];
    }
    // XG bank MSB 0 maps to row 0; program 0 selects pre-voice 0.
    std::fill(data.begin() + offsets[8], data.begin() + offsets[8] + 128,
              0xFF);
    data[offsets[8]] = lsb_rows ? 1 : 0;
    if (lsb_rows) {
        // LSB 41 maps to variation row 1; unassigned LSB 5 shares row 0.
        data[offsets[9] + 41] = 1;
    }
    // Pre-voice: one element covering all keys and velocities.
    uint8_t* pre = data.data() + offsets[13];
    pre[0] = 0;
    pre[1] = 1;
    uint8_t* elem = pre + 2;
    elem[0] = 0;    // sample selector 0
    elem[1] = 0;    // key low
    elem[2] = 127;  // key high
    elem[3] = 0;    // velocity low
    elem[4] = 127;  // velocity high
    elem[8] = element_delay;
    elem[9] = element_fade;
    elem[10] = vibrato_depth;
    elem[66] = static_cast<uint8_t>(pitch_center);
    elem[72] = release_byte;
    // Section 15 selector 0 -> record 0.
    uint8_t* rec = data.data() + offsets[16];
    rec[1] = 60;
    rec[5] = 2;     // a_before = 2 samples
    rec[8] = 8;     // b_after = 8 samples
    rec[11] = 32;   // anchor = 32 bytes
    rec[14] = 0;    // key low
    rec[15] = 127;  // key high
    return data;
}

struct ConfiguredEngine {
    sxg::ParamTables params;
    sxg::StaticTables render;
    sxg::NativeEngine engine;

    ConfiguredEngine()
        : params(sxg::parse_param_tables(
              sxg::embedded::param_tables,
              sxg::embedded::param_tables_size)),
          render(sxg::parse_static_tables(
              sxg::embedded::static_tables,
              sxg::embedded::static_tables_size)) {
        const std::vector<uint8_t> wave;
        engine.configure(params, render, wave, nullptr);
    }
};

}  // namespace

TEST_CASE("Native polyphony clamps 32..512 and keeps driver reserves") {
    ConfiguredEngine fixture;
    auto& engine = fixture.engine;

    // Driver sub_398B0 byte_516F0 defaults: drum part (channel 9) reserves
    // 0 voices; every melodic channel reserves 2. Reserves are independent
    // of the voice-pool polyphony target and stay configurable.
    auto check_default_reserves = [&]() {
        int sum = 0;
        for (int ch = 0; ch < 16; ++ch) {
            const int expected = ch == 9 ? 0 : 2;
            CHECK(engine.part(ch).element_reserve == expected);
            sum += engine.part(ch).element_reserve;
        }
        CHECK(sum == 30);
    };
    check_default_reserves();

    engine.set_polyphony(1);
    CHECK(engine.polyphony() == 32);
    check_default_reserves();

    engine.set_polyphony(48);
    CHECK(engine.polyphony() == 48);
    check_default_reserves();

    engine.set_polyphony(64);
    CHECK(engine.polyphony() == 64);
    check_default_reserves();

    // Explicit XG element-reserve writes replace the default and are not
    // clamped back to an effective floor of 2 (including 0/1 values).
    engine.sysex({0xF0, 0x43, 0x10, 0x4C, 0x08, 0x00, 0x00, 0x05, 0xF7});
    CHECK(engine.part(0).element_reserve == 5);
    engine.sysex({0xF0, 0x43, 0x10, 0x4C, 0x08, 0x01, 0x00, 0x01, 0xF7});
    CHECK(engine.part(1).element_reserve == 1);

    engine.set_polyphony(33);
    CHECK(engine.polyphony() == 33);
    CHECK(engine.part(0).element_reserve == 5);
    CHECK(engine.part(1).element_reserve == 1);
    CHECK(engine.part(2).element_reserve == 2);
    CHECK(engine.part(9).element_reserve == 0);

    engine.set_polyphony(600);
    CHECK(engine.polyphony() == 512);
    CHECK(engine.part(0).element_reserve == 5);
    CHECK(engine.part(1).element_reserve == 1);
    CHECK(engine.part(9).element_reserve == 0);
}

TEST_CASE("Native voice pool uses driver FIFO slot order and min-note avoidance") {
    sxg::ParamTables params = sxg::parse_param_tables(
        sxg::embedded::param_tables, sxg::embedded::param_tables_size);
    sxg::StaticTables render = sxg::parse_static_tables(
        sxg::embedded::static_tables, sxg::embedded::static_tables_size);
    auto raw = make_native_melodic_metadata();
    auto meta = sxg::Metadata::parse(raw);
    std::vector<uint8_t> wave(128, 0);
    sxg::NativeEngine engine;
    engine.configure(params, render, wave, &meta);
    engine.set_polyphony(32);

    auto active_slots = [&]() {
        std::vector<int> slots;
        for (int i = 0; i < 512; ++i) {
            if ((engine.params().active_mask[static_cast<size_t>(i >> 5)] &
                 (1u << (i & 31))) != 0) {
                slots.push_back(i);
            }
        }
        return slots;
    };

    // Initial 512-slot pool shrunk to 32 leaves slots 480..511 active in
    // FIFO order; the first notes pop 480, 481, ...
    REQUIRE(engine.note_on(0, 60, 100));
    CHECK(active_slots() == std::vector<int>{480});
    REQUIRE(engine.note_on(0, 61, 100));
    CHECK(active_slots() == (std::vector<int>{480, 481}));

    // Fill all 32 active slots with notes 60..91. The next note steals the
    // lowest-priority voice chain; all held voices tie, and the lowest-note
    // avoidance rule keeps note 60 and steals note 61 (slot 481).
    for (int note = 62; note <= 91; ++note) {
        REQUIRE(engine.note_on(0, note, 100));
    }
    REQUIRE(active_slots().size() == 32);
    REQUIRE(engine.note_on(0, 92, 100));
    const auto after_steal = active_slots();
    REQUIRE(after_steal.size() == 32);
    CHECK(std::find(after_steal.begin(), after_steal.end(), 480) !=
          after_steal.end());
    CHECK(std::find(after_steal.begin(), after_steal.end(), 481) !=
          after_steal.end());
    // The stolen slot is pushed to the ring tail and immediately popped
    // again for the new note (pool was full), so slot 481 stays active.
    CHECK(engine.active_voice_count() == 32);
}

TEST_CASE("Drum Setup NRPNs keep default channel 10 separate from other channels") {
    ConfiguredEngine fixture;
    auto& engine = fixture.engine;

    auto nrpn_pitch = [&](int midi_channel, int note, int value) {
        engine.control_change(midi_channel, 99, 0x18);
        engine.control_change(midi_channel, 98, note);
        engine.control_change(midi_channel, 6, value);
        engine.control_change(midi_channel, 38, 0);
    };
    nrpn_pitch(8, 49, 30);
    CHECK(engine.drum_setup_shared(49).pitch_coarse == 30);
    CHECK(engine.drum_setup(49).pitch_coarse == 64);

    // A second non-default channel shares the same drum setup table.
    nrpn_pitch(2, 49, 60);
    CHECK(engine.drum_setup_shared(49).pitch_coarse == 60);
    CHECK(engine.drum_setup(49).pitch_coarse == 64);

    // MIDI channel 10 (part index 9) owns the isolated default drum table.
    nrpn_pitch(9, 49, 59);
    CHECK(engine.drum_setup(49).pitch_coarse == 59);
    CHECK(engine.drum_setup_shared(49).pitch_coarse == 60);

    // XG SysEx Drum Setup writes the default part table only.
    engine.sysex({0xF0, 0x43, 0x10, 0x4C, 0x30, 49, 0x00, 0x1E, 0xF7});
    CHECK(engine.drum_setup(49).pitch_coarse == 30);
    CHECK(engine.drum_setup_shared(49).pitch_coarse == 60);
}

TEST_CASE("NativeEngine XG drum decay NRPN shifts descriptor rate index") {
    sxg::ParamTables params = sxg::parse_param_tables(
        sxg::embedded::param_tables, sxg::embedded::param_tables_size);
    sxg::StaticTables render = sxg::parse_static_tables(
        sxg::embedded::static_tables, sxg::embedded::static_tables_size);
    std::vector<uint8_t> wave(4096, 0x80);
    auto meta = sxg::Metadata::parse(make_native_drum_metadata());
    sxg::NativeEngine engine;
    engine.configure(params, render, wave, &meta);
    engine.set_sample_rate(44100);

    auto decay_field = [&]() -> uint32_t {
        for (int i = 0; i < 512; ++i) {
            if ((engine.params().active_mask[static_cast<size_t>(i >> 5)] &
                 (1u << (i & 31))) == 0) {
                continue;
            }
            auto* voice = engine.params().voices[static_cast<size_t>(i)];
            if (voice == nullptr) continue;
            uint32_t value = 0;
            std::memcpy(&value, voice->bytes.data() + 292, sizeof(value));
            return value;
        }
        return 0;
    };

    REQUIRE(engine.note_on(9, 60, 100, 0x7F, 0, 0));
    const uint32_t plain = decay_field();
    // The synthetic descriptor has decay index 100; 44100 Hz rate scale 170.
    CHECK(plain == 163840u * 170u);
    engine.all_sound_off(9);

    engine.control_change(9, 99, 0x17);
    engine.control_change(9, 98, 60);
    engine.control_change(9, 6, 80);
    REQUIRE(engine.note_on(9, 60, 100, 0x7F, 0, 0));
    const uint32_t overridden = decay_field();
    // XG NRPN 0x17 adds (80 - 64) to the descriptor rate index: 100 -> 116.
    CHECK(overridden == 753664u * 170u);
    CHECK(overridden > plain);
}

TEST_CASE("NativeEngine caches pitch-bend cents at Pitch Bend messages") {
    ConfiguredEngine fixture;
    auto& engine = fixture.engine;
    engine.control_change(0, 101, 0);
    engine.control_change(0, 100, 0);
    engine.control_change(0, 6, 2);
    engine.control_change(0, 38, 0);
    engine.pitch_bend(0, 0x7F, 0x7F);
    // Driver sub_3459E clamps positive full scale to 8192 and scales by
    // 800 * range cents with an arithmetic >> 16.
    CHECK(engine.part(0).pitch_bend_cents == 200);

    // RPN 0/0 updates the stored range for the next Pitch Bend message only;
    // it does not retune the cached bend or already-sounding voices.
    engine.control_change(0, 101, 0);
    engine.control_change(0, 100, 0);
    engine.control_change(0, 6, 3);
    engine.control_change(0, 38, 2);
    CHECK(engine.part(0).pitch_bend_range == 3);
    CHECK(engine.part(0).pitch_bend_cents == 200);
    engine.pitch_bend(0, 0x7F, 0x7F);
    CHECK(engine.part(0).pitch_bend_cents == 300);

    // Negative full scale uses floor arithmetic and a fresh Pitch Bend.
    engine.pitch_bend(0, 0, 0);
    CHECK(engine.part(0).pitch_bend_cents == -300);

    // Driver RPN 0/0 clamps range to 24 unless extended mode is enabled.
    engine.control_change(0, 6, 32);
    engine.control_change(0, 38, 0);
    CHECK(engine.part(0).pitch_bend_range == 24);
    engine.pitch_bend(0, 0x7F, 0x7F);
    CHECK(engine.part(0).pitch_bend_cents == 2400);

    engine.control_change(0, 121, 0);
    CHECK(engine.part(0).pitch_bend == 8192);
    CHECK(engine.part(0).pitch_bend_cents == 0);
}

TEST_CASE("NativeEngine CC121 preserves CC71-C75 sound controllers") {
    ConfiguredEngine fixture;
    auto& engine = fixture.engine;
    engine.control_change(0, 7, 91);
    engine.control_change(0, 10, 92);
    engine.control_change(0, 11, 93);
    for (int cc = 71; cc <= 78; ++cc) {
        engine.control_change(0, cc, 20 + cc);
    }
    engine.control_change(0, 91, 94);
    engine.control_change(0, 93, 95);
    engine.control_change(0, 1, 17);
    engine.control_change(0, 64, 127);
    engine.control_change(0, 65, 127);
    engine.control_change(0, 66, 127);
    engine.control_change(0, 67, 127);

    engine.control_change(0, 121, 0);

    CHECK(engine.part(0).volume == 91);
    CHECK(engine.part(0).pan == 92);
    CHECK(engine.part(0).reverb_send == 94);
    CHECK(engine.part(0).chorus_send == 95);
    CHECK(engine.part(0).resonance == 91);
    CHECK(engine.part(0).release_time == 92);
    CHECK(engine.part(0).attack_time == 93);
    CHECK(engine.part(0).brightness == 94);
    CHECK(engine.part(0).decay_time == 95);
    CHECK(engine.part(0).vibrato_rate == 96);
    CHECK(engine.part(0).vibrato_depth == 97);
    CHECK(engine.part(0).vibrato_delay == 98);

    CHECK(engine.part(0).expression == 127);
    CHECK(engine.part(0).modulation == 0);
    CHECK(engine.part(0).sustain == 0);
    CHECK(engine.part(0).portamento == 0);
    CHECK(engine.part(0).sostenuto == 0);
    CHECK(engine.part(0).soft_pedal == 0);
}

TEST_CASE("NativeEngine XG/GS pitch bend SysEx honor allow_extended_pitch_bend") {
    ConfiguredEngine fixture;
    auto& engine = fixture.engine;
    auto gs_bend = [](uint8_t value) {
        return std::vector<uint8_t>{0xF0, 0x41, 0x10, 0x42, 0x12,
                                    0x40, 0x24, 0x10, value, 0x00, 0xF7};
    };
    auto xg_bend = [](uint8_t value) {
        return std::vector<uint8_t>{0xF0, 0x43, 0x10, 0x4C, 0x08,
                                    0x03, 0x23, value, 0x00, 0xF7};
    };
    engine.set_allow_extended_pitch_bend(false);
    engine.sysex(gs_bend(127));
    CHECK(engine.part(3).pitch_bend_range == 24);
    engine.sysex(xg_bend(127));
    CHECK(engine.part(3).pitch_bend_range == 24);
    engine.set_allow_extended_pitch_bend(true);
    engine.sysex(gs_bend(127));
    CHECK(engine.part(3).pitch_bend_range == 63);
    engine.sysex(xg_bend(127));
    CHECK(engine.part(3).pitch_bend_range == 63);
    engine.set_allow_extended_pitch_bend(false);
    engine.sysex(gs_bend(76));
    CHECK(engine.part(3).pitch_bend_range == 12);
    engine.sysex(xg_bend(76));
    CHECK(engine.part(3).pitch_bend_range == 12);
}

TEST_CASE("NativeEngine pitch-bend keeps raw LFO depth and live vibrato offset") {
    sxg::ParamTables params = sxg::parse_param_tables(
        sxg::embedded::param_tables, sxg::embedded::param_tables_size);
    sxg::StaticTables render = sxg::parse_static_tables(
        sxg::embedded::static_tables, sxg::embedded::static_tables_size);
    auto meta = sxg::Metadata::parse(make_native_melodic_metadata());
    std::vector<uint8_t> wave(64, 0);
    sxg::NativeEngine engine;
    engine.configure(params, render, wave, &meta);
    engine.set_sample_rate(44100);
    engine.set_lag_free_controllers(true);
    engine.control_change(0, 91, 0);
    engine.control_change(0, 93, 0);
    auto xg_part = [](uint8_t part, uint8_t low, uint8_t value) {
        return std::vector<uint8_t>{0xF0, 0x43, 0x10, 0x4C, 0x08,
                                    part, low, value, 0xF7};
    };
    engine.sysex(xg_part(0, 0x23, 0x58));  // Bend Pitch Control = +24 st
    REQUIRE(engine.note_on(0, 57, 127, 0, 0, 0));
    engine.control_change(0, 1, 127);

    int voice_index = -1;
    for (int i = 0; i < 512; ++i) {
        if ((engine.params().active_mask[static_cast<size_t>(i >> 5)] &
             (1u << (i & 31))) != 0 &&
            engine.params().voices[static_cast<size_t>(i)] != nullptr) {
            voice_index = i;
            break;
        }
    }
    REQUIRE(voice_index >= 0);
    sxg::VoiceParamState* voice =
        engine.params().voices[static_cast<size_t>(voice_index)];
    auto read_u32 = [voice](int off) {
        uint32_t value = 0;
        std::memcpy(&value, voice->bytes.data() + off, sizeof(value));
        return value;
    };
    auto write_u32 = [voice](int off, uint32_t value) {
        std::memcpy(voice->bytes.data() + off, &value, sizeof(value));
    };

    // Driver sub_37520 adds the raw 0..127 Bend LFO PMOD depth byte to the
    // CC1 LFO depth. Default raw 0 must not attenuate vibrato during bend.
    const uint32_t base_depth = read_u32(344);
    REQUIRE(base_depth > 0);
    engine.pitch_bend(0, 0, 0x20);  // value 4096, -12 semitones
    CHECK(read_u32(344) == base_depth);

    // An explicit Bend LFO PMOD depth must increase the LFO pitch depth at
    // the same bend.
    engine.sysex(xg_part(0, 0x26, 64));
    CHECK(read_u32(344) > base_depth);

    // A fast-MIDI pitch update between 128-frame control segments must
    // account for the current LFO phase/output at the new pitch word rather
    // than carrying the old rate-space delta unchanged.
    write_u32(20, 0x02000000u);  // LFO phase giving wave output 511
    const uint32_t stale_delta = 12345;
    write_u32(56, read_u32(60) + stale_delta);
    engine.pitch_bend(0, 0, 0x60);  // value 12288, +12 semitones
    const int32_t delta = static_cast<int32_t>(read_u32(56) - read_u32(60));
    const int32_t depth = static_cast<int32_t>(read_u32(100));
    CHECK(delta != static_cast<int32_t>(stale_delta));
    CHECK(depth > 0);
    CHECK(delta > 0);
}

TEST_CASE("NativeEngine NRPN 01 0A vibrato delay gates base pitch LFO") {
    sxg::ParamTables params = sxg::parse_param_tables(
        sxg::embedded::param_tables, sxg::embedded::param_tables_size);
    sxg::StaticTables render = sxg::parse_static_tables(
        sxg::embedded::static_tables, sxg::embedded::static_tables_size);
    auto meta = sxg::Metadata::parse(make_native_melodic_metadata(0, 0, 64));
    std::vector<uint8_t> wave(64, 0);
    auto render_depth = [&](int delay) {
        sxg::NativeEngine engine;
        engine.configure(params, render, wave, &meta);
        engine.set_sample_rate(44100);
        engine.set_lag_free_controllers(true);
        engine.control_change(0, 77, 127);  // vibrato depth
        engine.control_change(0, 99, 1);    // NRPN MSB 01
        engine.control_change(0, 98, 0x0A); // Vibrato Delay
        engine.control_change(0, 6, delay);
        REQUIRE(engine.note_on(0, 60, 100, 0, 0, 0));
        int voice_index = -1;
        for (int i = 0; i < 512; ++i) {
            if ((engine.params().active_mask[static_cast<size_t>(i >> 5)] &
                 (1u << (i & 31))) != 0 &&
                engine.params().voices[static_cast<size_t>(i)] != nullptr) {
                voice_index = i;
                break;
            }
        }
        REQUIRE(voice_index >= 0);
        sxg::VoiceParamState* voice =
            engine.params().voices[static_cast<size_t>(voice_index)];
        uint32_t depth = 0;
        std::memcpy(&depth, voice->bytes.data() + 344, sizeof(depth));
        return depth;
    };
    const uint32_t immediate = render_depth(64);
    const uint32_t delayed = render_depth(127);
    CHECK(immediate > 0);
    CHECK(delayed < immediate);
}

TEST_CASE("NativeEngine element vibrato delay/fade gates NRPN depth") {
    sxg::ParamTables params = sxg::parse_param_tables(
        sxg::embedded::param_tables, sxg::embedded::param_tables_size);
    sxg::StaticTables render = sxg::parse_static_tables(
        sxg::embedded::static_tables, sxg::embedded::static_tables_size);
    std::vector<uint8_t> wave(64, 0);
    auto find_voice = [](sxg::NativeEngine& engine) {
        for (int i = 0; i < 512; ++i) {
            if ((engine.params().active_mask[static_cast<size_t>(i >> 5)] &
                 (1u << (i & 31))) != 0 &&
                engine.params().voices[static_cast<size_t>(i)] != nullptr) {
                return i;
            }
        }
        return -1;
    };
    auto raw_depth = [](const sxg::VoiceParamState* voice) {
        uint32_t depth = 0;
        std::memcpy(&depth, voice->bytes.data() + 344, sizeof(depth));
        return depth;
    };

    // Program 73 (Flute) element byte 8 = 32 gives a 27-tick delay
    // (0.594 s) before the NRPN 01 09 base depth begins fading in.
    auto delay_meta = sxg::Metadata::parse(
        make_native_melodic_metadata(0, 0, 1, false, 32, 0));
    auto delayed = std::make_unique<sxg::NativeEngine>();
    delayed->configure(params, render, wave, &delay_meta);
    delayed->set_sample_rate(44100);
    delayed->set_lag_free_controllers(true);
    delayed->control_change(0, 99, 1);
    delayed->control_change(0, 98, 0x09);
    delayed->control_change(0, 6, 127);
    REQUIRE(delayed->note_on(0, 60, 100, 0, 0, 0));
    const int delayed_voice = find_voice(*delayed);
    REQUIRE(delayed_voice >= 0);
    const auto* delayed_state =
        delayed->params().voices[static_cast<size_t>(delayed_voice)];
    CHECK(raw_depth(delayed_state) == 0);
    std::vector<int16_t> pcm(512 * 2, 0);
    for (int i = 0; i < 40; ++i) delayed->render_block(512, pcm.data());
    CHECK(raw_depth(delayed_state) == 0);  // 0.464 s < 0.594 s
    for (int i = 0; i < 20; ++i) delayed->render_block(512, pcm.data());
    CHECK(raw_depth(delayed_state) > 0);   // 0.696 s, fade has started

    // Element byte 8 = 8 -> 9-tick delay, byte 9 = 4 -> step 5 to target
    // 30; the base depth steps through intermediate values to the target.
    auto fade_meta = sxg::Metadata::parse(
        make_native_melodic_metadata(0, 0, 3, false, 8, 4));
    auto fading = std::make_unique<sxg::NativeEngine>();
    fading->configure(params, render, wave, &fade_meta);
    fading->set_sample_rate(44100);
    fading->set_lag_free_controllers(true);
    fading->control_change(0, 99, 1);
    fading->control_change(0, 98, 0x09);
    fading->control_change(0, 6, 70);
    REQUIRE(fading->note_on(0, 60, 100, 0, 0, 0));
    const int fade_voice = find_voice(*fading);
    REQUIRE(fade_voice >= 0);
    const auto* fade_state = fading->params().voices[static_cast<size_t>(fade_voice)];
    CHECK(raw_depth(fade_state) == 0);
    for (int i = 0; i < 17; ++i) fading->render_block(512, pcm.data());
    CHECK(raw_depth(fade_state) == 0);  // 0.197 s < 9 * 0.022 s
    fading->render_block(512, pcm.data());
    const uint32_t first_step = raw_depth(fade_state);
    CHECK(first_step > 0);
    for (int i = 0; i < 12; ++i) fading->render_block(512, pcm.data());
    CHECK(raw_depth(fade_state) > first_step);
}

TEST_CASE("NativeEngine XG Multi Part reset applies Table 3-7 defaults") {
    ConfiguredEngine fixture;
    auto& engine = fixture.engine;
    auto check_part = [](const sxg::PartState& p, uint8_t ch) {
        const bool drum = ch == 9;
        CHECK(p.element_reserve == (drum ? 0 : 2));
        CHECK(p.bank_msb == (drum ? 0x7F : 0));
        CHECK(p.bank_lsb == 0);
        CHECK(p.program == 0);
        CHECK(p.rcv_channel == ch);
        CHECK(p.mono_poly == 1);
        CHECK(p.key_assign == 1);
        CHECK(p.part_mode == (drum ? 2 : 0));
        CHECK(p.note_shift == 0);
        CHECK(p.detune == 0);
        CHECK(p.velocity_sense_depth == 64);
        CHECK(p.velocity_sense_offset == 64);
        CHECK(p.volume == 100);
        CHECK(p.pan == 64);
        CHECK(p.note_limit_low == 0);
        CHECK(p.note_limit_high == 127);
        CHECK(p.velocity_limit_low == 0);
        CHECK(p.velocity_limit_high == 127);
        CHECK(p.dry_level == 127);
        CHECK(p.chorus_send == 0);
        CHECK(p.reverb_send == 40);
        CHECK(p.variation_send == 0);
        CHECK(p.vibrato_rate == 64);
        CHECK(p.vibrato_depth == 64);
        CHECK(p.vibrato_delay == 64);
        CHECK(p.brightness == 64);
        CHECK(p.resonance == 64);
        CHECK(p.attack_time == 64);
        CHECK(p.decay_time == 64);
        CHECK(p.release_time == 64);
        CHECK(p.pitch_bend_range == 2);
        std::array<int8_t, 12> scale{};
        CHECK(p.scale_tuning == scale);

        std::array<uint8_t, 0x70> expected{};
        expected[0x00] = static_cast<uint8_t>(drum ? 0 : 2);
        expected[0x01] = static_cast<uint8_t>(drum ? 0x7F : 0);
        expected[0x04] = ch;
        expected[0x05] = 1;
        expected[0x06] = 1;
        expected[0x07] = static_cast<uint8_t>(drum ? 2 : 0);
        expected[0x08] = 0x40;
        expected[0x09] = 0x08;
        expected[0x0B] = 0x64;
        expected[0x0C] = 0x40;
        expected[0x0D] = 0x40;
        expected[0x0E] = 0x40;
        expected[0x10] = 0x7F;
        expected[0x11] = 0x7F;
        expected[0x13] = 0x28;
        for (int i = 0x15; i <= 0x1C; ++i) expected[i] = 64;
        expected[0x1D] = expected[0x1E] = expected[0x1F] = 64;
        expected[0x20] = 0x0A;
        expected[0x23] = 0x42;
        expected[0x24] = expected[0x25] = 64;
        for (int i = 0x30; i <= 0x40; ++i) expected[i] = 1;
        for (int i = 0x41; i <= 0x4C; ++i) expected[i] = 64;
        expected[0x4D] = expected[0x4E] = expected[0x4F] = 64;
        expected[0x53] = expected[0x54] = expected[0x55] = 64;
        expected[0x59] = 0x10;
        expected[0x5A] = expected[0x5B] = expected[0x5C] = 64;
        expected[0x60] = 0x11;
        expected[0x61] = expected[0x62] = expected[0x63] = 64;
        expected[0x69] = expected[0x6A] = expected[0x6B] = expected[0x6C] = 64;
        expected[0x6E] = 0x7F;
        CHECK(p.xg_raw == expected);
    };
    for (uint8_t ch = 0; ch < 16; ++ch) {
        check_part(engine.part(ch), ch);
    }
    // XG System On restores the same defaults after parameter edits.
    engine.sysex({0xF0, 0x43, 0x10, 0x4C, 0x08, 0x00, 0x0B, 0x10, 0xF7});
    CHECK(engine.part(0).volume == 0x10);
    engine.sysex({0xF0, 0x43, 0x10, 0x4C, 0x00, 0x00, 0x7E, 0x00, 0xF7});
    for (uint8_t ch = 0; ch < 16; ++ch) {
        check_part(engine.part(ch), ch);
    }
}

TEST_CASE("NativeEngine XG RPN/NRPN missing handlers") {
    ConfiguredEngine fixture;
    auto& engine = fixture.engine;
    CHECK(engine.part(0).xg_raw[0x20] == 10);

    auto select_rpn = [&](int msb, int lsb) {
        engine.control_change(0, 101, msb);
        engine.control_change(0, 100, lsb);
    };
    auto write_rpn = [&](int msb, int lsb, int value) {
        select_rpn(msb, lsb);
        engine.control_change(0, 6, value);
        engine.control_change(0, 38, 0);
    };

    // RPN 00 05 follows the driver's 14-bit scaling into the part's
    // MW LFO pitch modulation depth (XG Multi Part 0x20).
    select_rpn(0, 5);
    engine.control_change(0, 6, 0);
    CHECK(engine.part(0).xg_raw[0x20] == 0);
    engine.control_change(0, 6, 1);
    CHECK(engine.part(0).xg_raw[0x20] == 20);
    engine.control_change(0, 6, 64);
    CHECK(engine.part(0).xg_raw[0x20] == 127);
    engine.control_change(0, 6, 0);
    engine.control_change(0, 38, 64);
    CHECK(engine.part(0).xg_raw[0x20] == 10);

    // RPN 00 03/04 have no tuning-program/bank implementation here: the
    // explicit handlers must leave all pitch/tuning state untouched.
    const auto before_rpn = engine.part(0);
    write_rpn(0, 3, 127);
    write_rpn(0, 4, 127);
    CHECK(engine.part(0).pitch_bend_range == before_rpn.pitch_bend_range);
    CHECK(engine.part(0).fine_tune_cents == before_rpn.fine_tune_cents);
    CHECK(engine.part(0).coarse_tune_semitones == before_rpn.coarse_tune_semitones);
    CHECK(engine.part(0).brightness == before_rpn.brightness);
    CHECK(engine.part(0).resonance == before_rpn.resonance);
    CHECK(engine.part(0).xg_raw[0x20] == before_rpn.xg_raw[0x20]);

    // Optional XG part NRPN effect blocks are explicit no-ops too.
    auto select_nrpn = [&](int channel, int msb, int lsb, int value) {
        engine.control_change(channel, 99, msb);
        engine.control_change(channel, 98, lsb);
        engine.control_change(channel, 6, value);
    };
    for (int lsb : {0x24, 0x25, 0x30, 0x31, 0x32, 0x33, 0x34, 0x35,
                    0x36, 0x37, 0x38, 0x39, 0x3A, 0x3B, 0x3C, 0x3D, 0x3E, 0x3F}) {
        select_nrpn(0, 1, lsb, 127);
    }
    CHECK(engine.part(0).brightness == before_rpn.brightness);
    CHECK(engine.part(0).resonance == before_rpn.resonance);
    CHECK(engine.part(0).xg_raw[0x20] == before_rpn.xg_raw[0x20]);

    const auto before_drum = engine.drum_setup(36);
    for (int msb : {0x24, 0x25, 0x30, 0x31, 0x32, 0x33, 0x34, 0x35,
                    0x36, 0x37, 0x38, 0x39, 0x3A, 0x3B, 0x3C, 0x3D, 0x3E, 0x3F,
                    0x40, 0x41}) {
        select_nrpn(9, msb, 36, 127);
    }
    CHECK(engine.drum_setup(36).mask == before_drum.mask);
    CHECK(engine.drum_setup(36).cutoff == before_drum.cutoff);
    CHECK(engine.drum_setup(36).resonance == before_drum.resonance);
    CHECK(engine.drum_setup(36).pitch_coarse == before_drum.pitch_coarse);
    CHECK(engine.drum_setup(36).level == before_drum.level);
}

TEST_CASE("NativeEngine CC72=0 keeps a finite release envelope") {
    sxg::ParamTables params = sxg::parse_param_tables(
        sxg::embedded::param_tables, sxg::embedded::param_tables_size);
    sxg::StaticTables render = sxg::parse_static_tables(
        sxg::embedded::static_tables, sxg::embedded::static_tables_size);
    auto meta = sxg::Metadata::parse(make_native_melodic_metadata(40));
    std::vector<uint8_t> wave(64, 0);
    sxg::NativeEngine engine;
    engine.configure(params, render, wave, &meta);
    engine.set_sample_rate(44100);
    auto active_voice_count = [&]() {
        int count = 0;
        for (size_t word = 0; word < engine.params().active_mask.size();
             ++word) {
            uint32_t bits =
                engine.params().active_mask[word];
            while (bits != 0) {
                count += static_cast<int>(bits & 1u);
                bits >>= 1;
            }
        }
        return count;
    };
    engine.control_change(0, 72, 0);
    REQUIRE(engine.note_on(0, 60, 100, 0, 0, 0));
    const int before_release = active_voice_count();
    REQUIRE(before_release > 0);
    engine.note_off(0, 60);
    // CC72=0 is the shortest release setting, not a hard voice kill: the
    // release envelope runs before the voice retires.
    CHECK(active_voice_count() == before_release);
    // Release index >= 0x60 takes the driver's sub_16D60/spare-tail field
    // snapshot: target0/1 hold the current level, rate0/1 jump to silence,
    // and the pending voice-start delay is bypassed.
    int slot = -1;
    for (int i = 0; i < 512; ++i) {
        if ((engine.params().active_mask[static_cast<size_t>(i >> 5)] &
             (1u << (i & 31))) != 0) {
            slot = i;
            break;
        }
    }
    REQUIRE(slot >= 0);
    const uint8_t* v = engine.params().voices[static_cast<size_t>(slot)]->bytes.data();
    auto field = [&](int off) {
        uint32_t value = 0;
        std::memcpy(&value, v + off, sizeof(value));
        return value;
    };
    const uint32_t current = field(64);
    CHECK((field(24) & 0x20u) != 0);
    CHECK(field(276) == current);
    CHECK(field(280) == current);
    CHECK(field(264) == current);
    CHECK(field(288) == 0x07FF0000u);
    CHECK(field(292) == 0x07FF0000u);
    CHECK(field(268) == 0x07FF0000u);
    CHECK(engine.params().pending_frames[static_cast<size_t>(slot)] == 0);
}

TEST_CASE("NativeEngine LSB 0 restores capital bank after variation LSB") {
    sxg::ParamTables params = sxg::parse_param_tables(
        sxg::embedded::param_tables, sxg::embedded::param_tables_size);
    sxg::StaticTables render = sxg::parse_static_tables(
        sxg::embedded::static_tables, sxg::embedded::static_tables_size);
    auto meta = sxg::Metadata::parse(make_native_melodic_metadata(0, 0, 0, true));
    std::vector<uint8_t> wave(64, 0);
    sxg::NativeEngine engine;
    engine.configure(params, render, wave, &meta);

    engine.control_change(0, 0, 0);
    engine.control_change(0, 32, 41);
    engine.program_change(0, 5);
    CHECK(engine.part(0).active_bank_lsb == 41);

    // Explicit LSB 0 selects the capital bank with the same program number.
    engine.control_change(0, 32, 0);
    engine.program_change(0, 5);
    CHECK(engine.part(0).active_bank_lsb == 0);

    // An unassigned variation LSB still reverts to the last assigned LSB.
    engine.control_change(0, 32, 41);
    engine.program_change(0, 5);
    engine.control_change(0, 32, 5);
    engine.program_change(0, 5);
    CHECK(engine.part(0).active_bank_lsb == 41);
}

TEST_CASE("Vampire placeholder variations fall back to capital tone") {
    sxg::ParamTables params = sxg::parse_param_tables(
        sxg::embedded::param_tables, sxg::embedded::param_tables_size);
    sxg::StaticTables render = sxg::parse_static_tables(
        sxg::embedded::static_tables, sxg::embedded::static_tables_size);
    auto meta = sxg::Metadata::parse(make_vampire_placeholder_metadata());
    REQUIRE(meta.layout == sxg::RomLayout::Vampire);
    std::vector<uint8_t> wave(4096, 0);
    sxg::NativeEngine engine;
    engine.configure(params, render, wave, &meta);

    // Missing "Grand Pno" placeholder in variation row 64 falls back to
    // bank 0 LSB 0 program 5.
    engine.control_change(0, 0, 0);
    engine.control_change(0, 32, 64);
    engine.program_change(0, 5);
    CHECK(engine.part(0).active_program == 5);
    CHECK(engine.part(0).active_bank_lsb == 0);
    CHECK(engine.part(0).active_patch_valid);

    // Missing "Empty" placeholder also falls back to the same program.
    engine.control_change(0, 32, 64);
    engine.program_change(0, 8);
    CHECK(engine.part(0).active_program == 8);
    CHECK(engine.part(0).active_bank_lsb == 0);
    CHECK(engine.part(0).active_patch_valid);

    // A real variation patch stays on row 64.
    engine.control_change(0, 32, 64);
    engine.program_change(0, 7);
    CHECK(engine.part(0).active_program == 7);
    CHECK(engine.part(0).active_bank_lsb == 64);
    CHECK(engine.part(0).active_patch_valid);
}

TEST_CASE("TyRUS FREE placeholder variations fall back to capital tone") {
    sxg::ParamTables params = sxg::parse_param_tables(
        sxg::embedded::param_tables, sxg::embedded::param_tables_size);
    sxg::StaticTables render = sxg::parse_static_tables(
        sxg::embedded::static_tables, sxg::embedded::static_tables_size);
    auto meta = sxg::Metadata::parse(make_tyrus_placeholder_metadata());
    REQUIRE(meta.layout == sxg::RomLayout::TyRus);
    std::vector<uint8_t> wave(4096, 0);
    sxg::NativeEngine engine;
    engine.configure(params, render, wave, &meta);

    auto select = [&](int lsb, int program) {
        engine.control_change(0, 0, 0);
        engine.control_change(0, 32, lsb);
        engine.program_change(0, program);
    };
    // TyRUS row 1 slots are "      FREE      " placeholders; bank 0 LSB 1
    // falls back to the capital row 0 program (Strings 1 for MIDI PC 49).
    select(1, 48);
    CHECK(engine.part(0).active_program == 48);
    CHECK(engine.part(0).active_bank_lsb == 0);
    CHECK(engine.part(0).active_patch_valid);

    select(1, 68);
    CHECK(engine.part(0).active_program == 68);
    CHECK(engine.part(0).active_bank_lsb == 0);
    CHECK(engine.part(0).active_patch_valid);

    // Real variation entries stay on LSB 1, including a name that merely
    // ends in "FREE      " (not the exact placeholder string).
    select(1, 5);
    CHECK(engine.part(0).active_program == 5);
    CHECK(engine.part(0).active_bank_lsb == 1);
    CHECK(engine.part(0).active_patch_valid);

    select(1, 88);
    CHECK(engine.part(0).active_program == 88);
    CHECK(engine.part(0).active_bank_lsb == 1);
    CHECK(engine.part(0).active_patch_valid);
}

TEST_CASE("NativeEngine XG SysEx program selection is authoritative") {
    sxg::ParamTables params = sxg::parse_param_tables(
        sxg::embedded::param_tables, sxg::embedded::param_tables_size);
    sxg::StaticTables render = sxg::parse_static_tables(
        sxg::embedded::static_tables, sxg::embedded::static_tables_size);
    auto meta = sxg::Metadata::parse(make_native_melodic_metadata());
    std::vector<uint8_t> wave(64, 0);
    sxg::NativeEngine engine;
    engine.configure(params, render, wave, &meta);
    auto xg_part = [](uint8_t part, uint8_t low, uint8_t value) {
        return std::vector<uint8_t>{0xF0, 0x43, 0x10, 0x4C, 0x08,
                                    part, low, value, 0xF7};
    };

    // Receive Bank Select and Program Change switches off: XG SysEx part
    // bank/program selection is not gated by MIDI receive switches.
    engine.sysex(xg_part(0, 0x40, 0));
    engine.sysex(xg_part(0, 0x32, 0));
    engine.sysex(xg_part(0, 0x01, 121));
    engine.sysex(xg_part(0, 0x02, 0));
    engine.sysex(xg_part(0, 0x03, 0x50));
    CHECK(engine.part(0).active_bank_msb == 121);
    CHECK(engine.part(0).active_bank_lsb == 0);
    CHECK(engine.part(0).active_program == 0x50);
    CHECK(engine.part(0).sysex_program_locked);
    CHECK(engine.part(0).bank_from_sysex);

    // MIDI PC is still blocked while Receive Program Change is off.
    engine.program_change(0, 0x22);
    CHECK(engine.part(0).active_program == 0x50);

    // Stale frontend note-on bank/program arguments must not overwrite the
    // SysEx-selected pending state, even with Bank Select receive off.
    engine.note_on(0, 60, 100, 0, 0, 0);
    CHECK(engine.part(0).bank_msb == 121);
    CHECK(engine.part(0).bank_lsb == 0);
    CHECK(engine.part(0).program == 0x50);

    // Re-enable PC receive: PC keeps the SysEx-selected bank even though
    // Bank Select receive remains off.
    engine.sysex(xg_part(0, 0x32, 1));
    engine.program_change(0, 0x22);
    CHECK(engine.part(0).active_bank_msb == 121);
    CHECK(engine.part(0).active_bank_lsb == 0);
    CHECK(engine.part(0).active_program == 0x22);
    CHECK_FALSE(engine.part(0).sysex_program_locked);
    CHECK(engine.part(0).bank_from_sysex);

    // A stale note-on after PC must not restore the player's cached bank.
    engine.note_on(0, 60, 100, 0, 0, 0x22);
    CHECK(engine.part(0).bank_msb == 121);
    CHECK(engine.part(0).bank_lsb == 0);

    // Re-enabling Bank Select lets CC0/32 take over again.
    engine.sysex(xg_part(0, 0x40, 1));
    engine.control_change(0, 0, 81);
    engine.control_change(0, 32, 112);
    engine.program_change(0, 0x15);
    CHECK(engine.part(0).active_bank_msb == 81);
    CHECK(engine.part(0).active_bank_lsb == 112);
    CHECK(engine.part(0).active_program == 0x15);
    CHECK_FALSE(engine.part(0).bank_from_sysex);

    // XG All Parameter Reset clears the SysEx locks and pending state.
    engine.sysex({0xF0, 0x43, 0x10, 0x4C, 0x00, 0x00, 0x7F, 0x00, 0xF7});
    CHECK_FALSE(engine.part(0).sysex_program_locked);
    CHECK_FALSE(engine.part(0).bank_from_sysex);
    CHECK(engine.part(0).active_bank_msb == 0);
    CHECK(engine.part(0).active_bank_lsb == 0);
    CHECK(engine.part(0).active_program == 0);

    // Channel 10 default-drum reservation applies to Bank Select CC, not XG
    // SysEx part bank/program selection.
    engine.sysex(xg_part(9, 0x01, 121));
    engine.sysex(xg_part(9, 0x02, 0));
    engine.sysex(xg_part(9, 0x03, 0));
    CHECK(engine.part(9).active_bank_msb == 121);
    engine.sysex({0xF0, 0x7E, 0x7F, 0x09, 0x01, 0xF7});  // GM On
    engine.sysex(xg_part(9, 0x01, 0));
    engine.sysex(xg_part(9, 0x02, 1));
    engine.sysex(xg_part(9, 0x03, 0));
    CHECK(engine.part(9).active_bank_msb == 0);
}

TEST_CASE("NativeEngine GM mode ignores NRPN and Bank Select CC") {
    ConfiguredEngine fixture;
    auto& engine = fixture.engine;
    auto xg_part = [](uint8_t part, uint8_t low, uint8_t value) {
        return std::vector<uint8_t>{0xF0, 0x43, 0x10, 0x4C, 0x08,
                                    part, low, value, 0xF7};
    };
    engine.sysex({0xF0, 0x7E, 0x7F, 0x09, 0x01, 0xF7});  // GM On
    CHECK(engine.part(0).xg_raw[0x37] == 0);
    CHECK(engine.part(0).xg_raw[0x40] == 0);

    // NRPN is ignored in GM mode even if the receive switch is re-enabled.
    const uint8_t brightness = engine.part(0).brightness;
    engine.control_change(0, 99, 1);
    engine.control_change(0, 98, 0x20);
    engine.control_change(0, 6, 0);
    CHECK(engine.part(0).brightness == brightness);
    engine.sysex(xg_part(0, 0x37, 1));
    engine.control_change(0, 99, 1);
    engine.control_change(0, 98, 0x20);
    engine.control_change(0, 6, 127);
    CHECK(engine.part(0).brightness == brightness);

    // XG SysEx part selection works in GM mode.
    engine.sysex(xg_part(0, 0x01, 0));
    engine.sysex(xg_part(0, 0x02, 1));
    engine.sysex(xg_part(0, 0x03, 0x33));
    CHECK(engine.part(0).active_bank_lsb == 1);
    CHECK(engine.part(0).active_program == 0x33);

    // CC Bank Select remains ignored until its receive switch is re-enabled.
    engine.control_change(0, 0, 0);
    engine.control_change(0, 32, 0);
    engine.program_change(0, 0x34);
    CHECK(engine.part(0).active_bank_lsb == 1);
    CHECK(engine.part(0).active_program == 0x34);
    engine.sysex(xg_part(0, 0x40, 1));
    engine.control_change(0, 0, 0);
    engine.control_change(0, 32, 0);
    engine.program_change(0, 0x34);
    CHECK(engine.part(0).active_bank_lsb == 0);
    CHECK(engine.part(0).active_program == 0x34);
}

TEST_CASE("NativeEngine XG SysEx bank selection enables channel 10 melodic part") {
    sxg::ParamTables params = sxg::parse_param_tables(
        sxg::embedded::param_tables, sxg::embedded::param_tables_size);
    sxg::StaticTables render = sxg::parse_static_tables(
        sxg::embedded::static_tables, sxg::embedded::static_tables_size);
    auto meta = sxg::Metadata::parse(make_native_melodic_metadata());
    auto render_channel = [&](int channel, uint8_t part) {
        std::vector<uint8_t> wave(64, 0);
        sxg::NativeEngine engine;
        engine.configure(params, render, wave, &meta);
        engine.set_sample_rate(44100);
        auto xg_part = [](uint8_t p, uint8_t low, uint8_t value) {
            return std::vector<uint8_t>{0xF0, 0x43, 0x10, 0x4C, 0x08,
                                        p, low, value, 0xF7};
        };
        engine.sysex(xg_part(part, 0x01, 0));
        engine.sysex(xg_part(part, 0x02, 0));
        engine.sysex(xg_part(part, 0x03, 0));
        REQUIRE(engine.note_on(channel, 60, 100, 0, 0, 0));
        std::vector<int16_t> pcm(512 * 2, 0);
        engine.render_block(512, pcm.data());
        return pcm;
    };
    const std::vector<int16_t> channel0 = render_channel(0, 0);
    const std::vector<int16_t> channel9 = render_channel(9, 9);
    REQUIRE(channel0 == channel9);
}

TEST_CASE("NativeEngine CC126/CC127 mono/poly ignore controller value") {
    sxg::ParamTables params = sxg::parse_param_tables(
        sxg::embedded::param_tables, sxg::embedded::param_tables_size);
    sxg::StaticTables render = sxg::parse_static_tables(
        sxg::embedded::static_tables, sxg::embedded::static_tables_size);
    auto meta = sxg::Metadata::parse(make_native_melodic_metadata());
    std::vector<uint8_t> wave(128, 0);
    sxg::NativeEngine engine;
    engine.configure(params, render, wave, &meta);
    engine.set_sample_rate(44100);
    engine.control_change(0, 91, 0);
    engine.control_change(0, 93, 0);

    // Driver sub_33546 hard-stops the part's voices (sub_3952A +
    // sub_37BAA), not the CC123 release path: Hold1 cannot defer the flush
    // and already-released tails are stopped too.
    engine.control_change(0, 64, 127);
    REQUIRE(engine.note_on(0, 48, 100));
    REQUIRE(engine.note_on(0, 60, 100));
    REQUIRE(engine.active_voice_count() == 2);
    engine.control_change(0, 126, 0);
    CHECK(engine.active_voice_count() == 0);
    engine.control_change(0, 64, 0);
    engine.control_change(0, 127, 1);
    REQUIRE(engine.note_on(0, 48, 100));
    engine.note_off(0, 48);
    REQUIRE(engine.active_voice_count() == 1);
    engine.control_change(0, 126, 0);
    CHECK(engine.active_voice_count() == 0);

    // Any CC126 value enables mono: the second note reuses the first voice.
    for (int value : {0, 1, 2, 64, 127}) {
        engine.all_sound_off(0);
        engine.control_change(0, 126, value);
        CHECK(engine.part(0).mono_poly == 0);
        REQUIRE(engine.note_on(0, 48, 100));
        REQUIRE(engine.note_on(0, 60, 100));
        CHECK(engine.active_voice_count() == 1);
    }
    // Mono Note Off follows the normal amplitude-envelope release phase
    // instead of deactivating the last mono voice immediately.
    engine.all_sound_off(0);
    engine.control_change(0, 126, 0);
    REQUIRE(engine.note_on(0, 48, 100));
    engine.note_off(0, 48);
    CHECK(engine.active_voice_count() == 1);
    // Any CC127 value restores poly mode: both notes allocate voices.
    for (int value : {0, 1, 2, 64, 127}) {
        engine.all_sound_off(0);
        engine.control_change(0, 127, value);
        CHECK(engine.part(0).mono_poly == 1);
        REQUIRE(engine.note_on(0, 48, 100));
        REQUIRE(engine.note_on(0, 60, 100));
        CHECK(engine.active_voice_count() == 2);
    }
    // With portamento active, CC126=0 and CC127=127 still toggle the mode
    // exactly like values 1/0 in the fixed legato-portamento path.
    engine.all_sound_off(0);
    engine.control_change(0, 65, 127);
    engine.control_change(0, 5, 32);
    engine.control_change(0, 126, 0);
    CHECK(engine.part(0).mono_poly == 0);
    REQUIRE(engine.note_on(0, 48, 100));
    REQUIRE(engine.note_on(0, 60, 100));
    CHECK(engine.active_voice_count() == 1);
    engine.all_sound_off(0);
    engine.control_change(0, 127, 127);
    CHECK(engine.part(0).mono_poly == 1);
    REQUIRE(engine.note_on(0, 48, 100));
    REQUIRE(engine.note_on(0, 60, 100));
    CHECK(engine.active_voice_count() == 2);
}

TEST_CASE("NativeEngine mono release completion frees the voice slot") {
    sxg::ParamTables params = sxg::parse_param_tables(
        sxg::embedded::param_tables, sxg::embedded::param_tables_size);
    sxg::StaticTables render = sxg::parse_static_tables(
        sxg::embedded::static_tables, sxg::embedded::static_tables_size);
    // Release index 126 (element release 120 + centered pitch) completes the
    // amplitude envelope within a block.
    auto meta = sxg::Metadata::parse(
        make_native_melodic_metadata(120, 64));
    std::vector<uint8_t> wave(128, 0);
    sxg::NativeEngine engine;
    engine.configure(params, render, wave, &meta);
    engine.set_sample_rate(44100);
    engine.control_change(0, 91, 0);
    engine.control_change(0, 93, 0);
    engine.control_change(0, 126, 0);
    REQUIRE(engine.note_on(0, 48, 100));
    engine.note_off(0, 48);
    REQUIRE(engine.active_voice_count() == 1);
    std::vector<int16_t> pcm(512 * 2, 0);
    for (int block = 0; block < 16 && engine.active_voice_count() != 0;
         ++block) {
        engine.render_block(512, pcm.data());
    }
    CHECK(engine.active_voice_count() == 0);
    // The freed mono slot is reusable for a following note.
    REQUIRE(engine.note_on(0, 60, 100));
    CHECK(engine.active_voice_count() == 1);
}

TEST_CASE("NativeEngine drum descriptor byte 9 controls Note Off release") {
    sxg::ParamTables params = sxg::parse_param_tables(
        sxg::embedded::param_tables, sxg::embedded::param_tables_size);
    sxg::StaticTables render = sxg::parse_static_tables(
        sxg::embedded::static_tables, sxg::embedded::static_tables_size);
    std::vector<uint8_t> wave(4096, 0x80);

    auto release_target_after_note_off = [&](uint8_t receive_note_off) {
        auto meta = sxg::Metadata::parse(
            make_native_drum_metadata(receive_note_off, 1000));
        auto engine = std::make_unique<sxg::NativeEngine>();
        engine->configure(params, render, wave, &meta);
        engine->set_sample_rate(44100);
        REQUIRE(engine->note_on(9, 60, 100, 0x7F, 0, 0));
        auto* voice = engine->params().voices[0];
        REQUIRE(voice != nullptr);
        engine->note_off(9, 60);
        uint32_t target = 0;
        std::memcpy(&target, voice->bytes.data() + 264, sizeof(target));
        return std::make_pair(target, engine->active_voice_count());
    };

    // Driver sub_3A883 copies drum descriptor byte 9 into voice+141.
    // Nonzero means Note Off releases the voice (even though bytes 14/15
    // carry release/decay data, as in Analog Kit note 28).
    const auto released = release_target_after_note_off(1);
    CHECK(released.first == 0x07F80000u);
    CHECK(released.second == 1);

    // Clear byte 9 keeps the one-shot sounding on Note Off; the slot frees
    // only when the sample finishes.
    const auto ignored = release_target_after_note_off(0);
    CHECK(ignored.first == 0u);
    CHECK(ignored.second == 1);
}

TEST_CASE("NativeEngine one-shot drum voices retire and free active slots") {
    sxg::ParamTables params = sxg::parse_param_tables(
        sxg::embedded::param_tables, sxg::embedded::param_tables_size);
    sxg::StaticTables render = sxg::parse_static_tables(
        sxg::embedded::static_tables, sxg::embedded::static_tables_size);
    auto meta = sxg::Metadata::parse(make_native_drum_metadata());
    std::vector<uint8_t> wave(64, 0x80);
    sxg::NativeEngine engine;
    engine.configure(params, render, wave, &meta);
    engine.set_sample_rate(44100);
    REQUIRE(engine.active_voice_count() == 0);
    REQUIRE(engine.note_on(9, 60, 100, 0x7F, 0, 0));
    CHECK(engine.active_voice_count() == 1);
    // One-shot percussion ignores Note Off, but its slot is reusable and
    // retires when the sample reaches its end.
    engine.note_off(9, 60);
    CHECK(engine.active_voice_count() == 1);
    std::vector<int16_t> pcm(512 * 2, 0);
    for (int block = 0; block < 4 && engine.active_voice_count() != 0; ++block) {
        engine.render_block(512, pcm.data());
    }
    CHECK(engine.active_voice_count() == 0);
}

TEST_CASE("Big-layout ext drum index uses LE16 descriptor field") {
    auto meta = sxg::Metadata::parse(
        make_native_big_ext_drum_metadata(127, 5));
    REQUIRE(meta.layout == sxg::RomLayout::SxgBig);
    const uint8_t* desc = meta.bytes.data() + meta.section_offsets[5];
    size_t available = 0;
    const uint8_t* voice =
        sxg::find_drum_ext_voice(meta, desc, &available);
    REQUIRE(voice != nullptr);
    CHECK(voice == meta.bytes.data() + meta.section_offsets[13] + 5 * 80);
    CHECK(voice[0] == 104);  // 99 + index, not ext voice 0
}

TEST_CASE("NativeEngine alt group chokes external drum voices") {
    sxg::ParamTables params = sxg::parse_param_tables(
        sxg::embedded::param_tables, sxg::embedded::param_tables_size);
    sxg::StaticTables render = sxg::parse_static_tables(
        sxg::embedded::static_tables, sxg::embedded::static_tables_size);
    auto raw = make_native_big_ext_drum_metadata(127);
    std::array<size_t, 17> offsets{};
    size_t offset = 0x64;
    for (size_t i = 0; i < 17; ++i) {
        offsets[i] = offset;
        offset += static_cast<size_t>(raw[0x20 + i * 4]) |
                  (static_cast<size_t>(raw[0x21 + i * 4]) << 8) |
                  (static_cast<size_t>(raw[0x22 + i * 4]) << 16) |
                  (static_cast<size_t>(raw[0x23 + i * 4]) << 24);
    }
    // Map note 62 to the same external descriptor and put both on alt group 1.
    raw[offsets[4] + 62 * 2] = 0;
    raw[offsets[4] + 62 * 2 + 1] = 0;
    raw[offsets[5] + 3] = 1;
    auto meta = sxg::Metadata::parse(raw);
    REQUIRE(meta.layout == sxg::RomLayout::SxgBig);
    std::vector<uint8_t> wave(4096, 0);
    for (size_t i = 0; i < wave.size(); i += 2) {
        wave[i] = 0xDC;
        wave[i + 1] = ((i / 2) & 1) ? 0x2C : 0xCC;
    }
    sxg::NativeEngine engine;
    engine.configure(params, render, wave, &meta);
    engine.set_sample_rate(44100);
    REQUIRE(engine.note_on(9, 60, 100, 0x7F, 0, 0));
    CHECK(engine.active_voice_count() == 1);
    std::vector<int16_t> pcm(512 * 2, 0);
    engine.render_block(512, pcm.data());
    REQUIRE(engine.note_on(9, 62, 100, 0x7F, 0, 0));
    // The previous external drum voice was on alt group 1 and is hard-stopped;
    // only the new note remains active.
    CHECK(engine.active_voice_count() == 1);
    engine.render_block(512, pcm.data());
    CHECK(engine.active_voice_count() == 1);
}

TEST_CASE("Big-layout ext drum voices honor descriptor volume byte") {
    sxg::ParamTables params = sxg::parse_param_tables(
        sxg::embedded::param_tables, sxg::embedded::param_tables_size);
    sxg::StaticTables render = sxg::parse_static_tables(
        sxg::embedded::static_tables, sxg::embedded::static_tables_size);
    auto render_peak = [&](uint8_t level) {
        auto meta = sxg::Metadata::parse(
            make_native_big_ext_drum_metadata(level));
        REQUIRE(meta.big_layout);
        std::vector<uint8_t> wave(4096, 0);
        for (size_t i = 0; i < wave.size(); i += 2) {
            wave[i] = 0xDC;
            wave[i + 1] = ((i / 2) & 1) ? 0x2C : 0xCC;  // +/- 0x1000
        }
        sxg::NativeEngine engine;
        engine.configure(params, render, wave, &meta);
        engine.set_sample_rate(44100);
        REQUIRE(engine.note_on(9, 60, 100, 0x7F, 0, 0));
        CHECK(engine.active_voice_count() == 1);
        CHECK(engine.part(9).bank_msb == 0x7F);
        std::vector<int16_t> pcm(512 * 2, 0);
        int peak = 0;
        for (int block = 0; block < 8; ++block) {
            engine.render_block(512, pcm.data());
            for (int16_t v : pcm) {
                peak = std::max(peak, std::abs(static_cast<int>(v)));
            }
        }
        CHECK(engine.active_voice_count() == 1);
        return peak;
    };
    const int full = render_peak(127);
    const int half = render_peak(64);
    REQUIRE(full > 0);
    CHECK(half < full);
}

TEST_CASE("Held ext drum cymbal keeps sounding past delayed decay") {
    sxg::ParamTables params = sxg::parse_param_tables(
        sxg::embedded::param_tables, sxg::embedded::param_tables_size);
    sxg::StaticTables render = sxg::parse_static_tables(
        sxg::embedded::static_tables, sxg::embedded::static_tables_size);
    auto raw = make_native_big_ext_drum_metadata(127);
    std::array<size_t, 17> offsets{};
    size_t offset = 0x64;
    for (size_t i = 0; i < 17; ++i) {
        offsets[i] = offset;
        offset += static_cast<size_t>(raw[0x20 + i * 4]) |
                  (static_cast<size_t>(raw[0x21 + i * 4]) << 8) |
                  (static_cast<size_t>(raw[0x22 + i * 4]) << 16) |
                  (static_cast<size_t>(raw[0x23 + i * 4]) << 24);
    }
    // Model a non-looping VampireXG cymbal ext voice: negative attack
    // (element 69 = 63), full-volume stage-1/2 targets, and a 250 ms sample.
    uint8_t* elem = raw.data() + offsets[13] + 2;
    elem[69] = 63;
    elem[70] = 0;
    elem[71] = 0;
    elem[72] = 0;
    elem[73] = 127;
    elem[74] = 127;
    uint8_t* rec = raw.data() + offsets[16];
    rec[1] = 64;
    put_be24(rec + 3, 11025);  // A = 11025 frames
    put_be24(rec + 6, 0);      // B = 0 -> non-looping
    rec[9] = 0;
    put_be24(rec + 10, 22050); // anchor = 22050 bytes
    auto meta = sxg::Metadata::parse(raw);
    std::vector<uint8_t> wave(32768, 0);
    for (size_t i = 0; i < wave.size(); i += 2) {
        wave[i] = 0xDC;
        wave[i + 1] = ((i / 2) & 1) ? 0x2C : 0xCC;  // +/- 0x1000
    }
    sxg::NativeEngine engine;
    engine.configure(params, render, wave, &meta);
    engine.set_sample_rate(44100);
    engine.control_change(9, 91, 0);
    engine.control_change(9, 93, 0);
    engine.control_change(9, 94, 0);
    REQUIRE(engine.note_on(9, 60, 100, 0x7F, 0, 0));
    std::vector<int16_t> pcm(512 * 2, 0);
    int early_peak = 0;
    int late_peak = 0;
    for (int block = 0; block < 20; ++block) {
        engine.render_block(512, pcm.data());
        int peak = 0;
        for (int16_t v : pcm) {
            peak = std::max(peak, std::abs(static_cast<int>(v)));
        }
        if (block < 4) early_peak = std::max(early_peak, peak);
        if (block >= 12) late_peak = std::max(late_peak, peak);
    }
    CHECK(early_peak > 0);
    CHECK(late_peak > early_peak / 2);
    CHECK(engine.active_voice_count() == 1);
}

TEST_CASE("Native voice stealing honors configurable part reserves and released voices") {
    sxg::ParamTables params = sxg::parse_param_tables(
        sxg::embedded::param_tables, sxg::embedded::param_tables_size);
    sxg::StaticTables render = sxg::parse_static_tables(
        sxg::embedded::static_tables, sxg::embedded::static_tables_size);
    std::vector<uint8_t> wave(128, 0);

    auto fill_channel = [](sxg::NativeEngine& engine, int channel, int count,
                           int base_note) {
        for (int i = 0; i < count; ++i) {
            REQUIRE(engine.note_on(channel, base_note + i, 100));
        }
    };

    // Default reserves (melodic 2, drum 0): fill channel 1 over its reserve
    // while channel 0 sits exactly at its reserve, then request a new
    // channel-0 note. The over-reserve channel-1 voice is stolen; channel 0
    // keeps all three notes.
    {
        auto meta = sxg::Metadata::parse(make_native_melodic_metadata());
        sxg::NativeEngine engine;
        engine.configure(params, render, wave, &meta);
        engine.set_polyphony(32);
        fill_channel(engine, 0, 2, 60);
        fill_channel(engine, 1, 30, 60);
        REQUIRE(engine.active_voice_count() == 32);
        REQUIRE(engine.note_on(0, 62, 100));
        engine.all_sound_off(1);
        CHECK(engine.active_voice_count() == 3);
    }

    // Reserve values are the actual driver part+0 values, not clamped to a
    // minimum of 2. Raise channel 15's reserve to 5 and fill the pool while
    // every active part is at or below its reserve. A new channel-14 note has
    // no over-reserve part, so sub_3940A falls back to the requesting part
    // (channel 14) and leaves channel 15's five reserved voices intact.
    {
        auto meta = sxg::Metadata::parse(make_native_melodic_metadata());
        sxg::NativeEngine engine;
        engine.configure(params, render, wave, &meta);
        engine.set_polyphony(32);
        engine.sysex({0xF0, 0x43, 0x10, 0x4C, 0x08, 0x0F, 0x00, 0x05, 0xF7});
        REQUIRE(engine.part(15).element_reserve == 5);
        fill_channel(engine, 15, 5, 60);
        fill_channel(engine, 14, 1, 60);
        for (int ch = 0; ch <= 8; ++ch) {
            fill_channel(engine, ch, 2, 60);
        }
        for (int ch = 10; ch <= 13; ++ch) {
            fill_channel(engine, ch, 2, 60);
        }
        REQUIRE(engine.active_voice_count() == 32);
        REQUIRE(engine.note_on(14, 80, 100));
        engine.all_sound_off(14);
        CHECK(engine.active_voice_count() == 31);
    }

    // Released-voice preference (sub_39274): channel 0 has 3 voices over its
    // reserve of 2 with one note released; channel 1 has 29 held voices over
    // its reserve and is the higher internal part index. The new channel-1
    // note still steals channel 0's released tail, leaving channel 0 with 2
    // active voices (30 remain after channel 0 is silenced).
    {
        auto meta = sxg::Metadata::parse(make_native_melodic_metadata());
        sxg::NativeEngine engine;
        engine.configure(params, render, wave, &meta);
        engine.set_polyphony(32);
        fill_channel(engine, 0, 3, 60);
        fill_channel(engine, 1, 29, 60);
        REQUIRE(engine.active_voice_count() == 32);
        engine.note_off(0, 61);
        REQUIRE(engine.note_on(1, 100, 100));
        engine.all_sound_off(0);
        CHECK(engine.active_voice_count() == 30);
    }

    // Driver sub_3342B shrink behavior: while (512 - free ring count) exceeds
    // the new target it drains active voices through sub_392DC before moving
    // the old-new free slots to the inactive stack, so shrinking the pool
    // while notes are active retires those voices. NativeEngine clamps the
    // target to 32..512, so shrink 64 -> 63 rather than 32 -> 31.
    {
        auto meta = sxg::Metadata::parse(make_native_melodic_metadata());
        sxg::NativeEngine engine;
        engine.configure(params, render, wave, &meta);
        engine.set_polyphony(64);
        fill_channel(engine, 0, 5, 60);
        REQUIRE(engine.active_voice_count() == 5);
        engine.set_polyphony(63);
        CHECK(engine.active_voice_count() == 0);
        CHECK(engine.polyphony() == 63);
    }
}

TEST_CASE("NativeEngine XG velocity sense follows driver depth/offset formula") {
    sxg::ParamTables params = sxg::parse_param_tables(
        sxg::embedded::param_tables, sxg::embedded::param_tables_size);
    sxg::StaticTables render = sxg::parse_static_tables(
        sxg::embedded::static_tables, sxg::embedded::static_tables_size);
    auto meta = sxg::Metadata::parse(make_native_big_ext_drum_metadata(127));
    std::vector<uint8_t> wave(4096, 0);
    for (size_t i = 0; i < wave.size(); i += 2) {
        wave[i] = 0xDC;
        wave[i + 1] = ((i / 2) & 1) ? 0x2C : 0xCC;
    }
    auto render_note = [&](bool sense, int depth, int offset, int velocity) {
        sxg::NativeEngine engine;
        engine.configure(params, render, wave, &meta);
        engine.set_sample_rate(44100);
        engine.control_change(9, 91, 0);
        engine.control_change(9, 93, 0);
        if (sense) {
            engine.sysex({0xF0, 0x43, 0x10, 0x4C, 0x08, 9, 0x0C,
                          static_cast<uint8_t>(depth), 0xF7});
            engine.sysex({0xF0, 0x43, 0x10, 0x4C, 0x08, 9, 0x0D,
                          static_cast<uint8_t>(offset), 0xF7});
        }
        const bool started = engine.note_on(9, 60, velocity, 0x7F, 0, 0);
        std::vector<int16_t> pcm(2048 * 2, 0);
        if (started) {
            for (int block = 0; block < 4; ++block) {
                engine.render_block(512, pcm.data() + block * 512 * 2);
            }
        }
        return std::make_pair(started, pcm);
    };

    // Driver sub_3CA24: velocity*depth/64 + 2*offset - 128.
    // depth=127, offset=50, velocity=64 -> 127 + 100 - 128 = 99.
    const auto sensed99 = render_note(true, 127, 50, 64);
    const auto direct99 = render_note(false, 127, 50, 99);
    const auto direct113 = render_note(false, 127, 50, 113);
    REQUIRE(sensed99.first);
    REQUIRE(direct99.first);
    REQUIRE(std::any_of(sensed99.second.begin(), sensed99.second.end(),
                        [](int16_t v) { return v != 0; }));
    REQUIRE(sensed99.second == direct99.second);
    REQUIRE(direct99.second != direct113.second);

    // depth=0, offset=64 clamps the result to velocity 1 (the reference
    // minimum) instead of rejecting the Note On.
    const auto sensed1 = render_note(true, 0, 64, 100);
    const auto direct1 = render_note(false, 0, 64, 1);
    REQUIRE(sensed1.first);
    REQUIRE(direct1.first);
    REQUIRE(sensed1.second == direct1.second);
}

TEST_CASE("NativeEngine transforms sample-record lookup key") {
    sxg::ParamTables params = sxg::parse_param_tables(
        sxg::embedded::param_tables, sxg::embedded::param_tables_size);
    sxg::StaticTables render = sxg::parse_static_tables(
        sxg::embedded::static_tables, sxg::embedded::static_tables_size);
    std::vector<uint8_t> wave(256, 0);

    auto selected_anchor = [&](uint8_t scale_index, uint8_t center,
                               uint8_t transpose, int note,
                               int part_note_shift = 0) -> uint32_t {
        auto meta = sxg::Metadata::parse(make_native_melodic_split_metadata(
            scale_index, center, transpose));
        sxg::NativeEngine engine;
        engine.configure(params, render, wave, &meta);
        engine.set_sample_rate(44100);
        engine.set_lag_free_controllers(true);
        if (part_note_shift != 0) {
            engine.sysex({0xF0, 0x43, 0x10, 0x4C, 0x08, 0, 0x08,
                          static_cast<uint8_t>(64 + part_note_shift), 0xF7});
        }
        REQUIRE(engine.note_on(0, note, 100, 0, 0, 0));
        for (int i = 0; i < 512; ++i) {
            if ((engine.params().active_mask[static_cast<size_t>(i >> 5)] &
                 (1u << (i & 31))) == 0) {
                continue;
            }
            auto* voice = engine.params().voices[static_cast<size_t>(i)];
            if (voice == nullptr) continue;
            uint32_t anchor = 0;
            std::memcpy(&anchor, voice->bytes.data() + 328, sizeof(anchor));
            return anchor;
        }
        return 0;
    };

    CHECK(selected_anchor(0, 64, 64, 63) == 32);
    CHECK(selected_anchor(0, 64, 64, 64) == 64);
    // Element[13] transpose (-12) moves the record boundary down by 12 keys.
    CHECK(selected_anchor(0, 64, 52, 65) == 32);
    CHECK(selected_anchor(0, 64, 52, 76) == 64);
    // XG part note shift adds to the transformed lookup key.
    CHECK(selected_anchor(0, 64, 64, 65, -2) == 32);
    CHECK(selected_anchor(0, 64, 64, 66, -2) == 64);
    // Element[15]=1 scales 50% around center 64; negative transpose then
    // selects record 0 at note 65 and record 1 at note 67.
    CHECK(selected_anchor(1, 64, 63, 65) == 32);
    CHECK(selected_anchor(1, 64, 63, 67) == 64);
}

TEST_CASE("NativeEngine portamento uses the driver source-key sample base") {
    sxg::ParamTables params = sxg::parse_param_tables(
        sxg::embedded::param_tables, sxg::embedded::param_tables_size);
    sxg::StaticTables render = sxg::parse_static_tables(
        sxg::embedded::static_tables, sxg::embedded::static_tables_size);
    std::vector<uint8_t> wave(256, 0);

    auto first_voice = [&](sxg::NativeEngine& engine, uint32_t* anchor,
                           uint32_t* pitch) {
        for (int i = 0; i < 512; ++i) {
            if ((engine.params().active_mask[static_cast<size_t>(i >> 5)] &
                 (1u << (i & 31))) == 0) {
                continue;
            }
            auto* voice = engine.params().voices[static_cast<size_t>(i)];
            if (voice == nullptr) continue;
            std::memcpy(anchor, voice->bytes.data() + 328, sizeof(*anchor));
            std::memcpy(pitch, voice->bytes.data() + 340, sizeof(*pitch));
            return true;
        }
        return false;
    };

    {
        auto meta = sxg::Metadata::parse(
            make_native_melodic_split_metadata(0, 64, 64, 63));
        auto engine = std::make_unique<sxg::NativeEngine>();
        engine->configure(params, render, wave, &meta);
        engine->set_sample_rate(44100);
        engine->set_lag_free_controllers(true);
        REQUIRE(engine->note_on(0, 65, 100, 0, 0, 0));
        uint32_t source_anchor = 0, source_pitch = 0;
        REQUIRE(first_voice(*engine, &source_anchor, &source_pitch));
        REQUIRE(source_anchor == 64);
        engine->all_sound_off(0);
        REQUIRE(engine->active_voice_count() == 0);

        engine->control_change(0, 65, 127);
        engine->control_change(0, 5, 15);
        REQUIRE(engine->note_on(0, 50, 100, 0, 0, 0));
        uint32_t new_anchor = 0, initial_pitch = 0;
        REQUIRE(first_voice(*engine, &new_anchor, &initial_pitch));
        // Descending portamento selects the higher/source key's record and
        // starts at the source pitch word.
        CHECK(new_anchor == 64);
        CHECK(initial_pitch == source_pitch);
        std::vector<int16_t> pcm(512 * 2, 0);
        for (int block = 0; block < 12; ++block) {
            engine->render_block(512, pcm.data());
        }
        uint32_t final_anchor = 0, final_pitch = 0;
        REQUIRE(first_voice(*engine, &final_anchor, &final_pitch));
        CHECK(final_anchor == 64);
        CHECK(final_pitch != source_pitch);
    }
    {
        // Driver part+203 defaults to 60. With portamento enabled before the
        // first note, note 50 uses source key 60 for the sample/pitch base.
        auto meta = sxg::Metadata::parse(
            make_native_melodic_split_metadata(0, 64, 64, 55));
        auto engine = std::make_unique<sxg::NativeEngine>();
        engine->configure(params, render, wave, &meta);
        engine->set_sample_rate(44100);
        engine->set_lag_free_controllers(true);
        engine->control_change(0, 65, 127);
        engine->control_change(0, 5, 15);
        REQUIRE(engine->note_on(0, 50, 100, 0, 0, 0));
        uint32_t anchor = 0, pitch = 0;
        REQUIRE(first_voice(*engine, &anchor, &pitch));
        CHECK(anchor == 64);  // source key 60 lies in the upper record
    }
}

TEST_CASE("NativeEngine Universal 09/0A handlers apply all pairs and 09/02 is a no-op") {
    ConfiguredEngine fixture;
    auto& engine = fixture.engine;

    // 09/01: reset six destination defaults, then apply every pp/rr pair
    // (trailing pairs are not ignored). Pair 3 -> raw 0x50 = 0x11 and
    // pair 2 -> raw 0x4F = 0x7F; untouched destinations stay at defaults.
    engine.sysex({0xF0, 0x7F, 0x7F, 0x09, 0x01, 0x00,
                  0x03, 0x11, 0x02, 0x7F, 0xF7});
    CHECK(engine.part(0).xg_raw[0x4D] == 64);
    CHECK(engine.part(0).xg_raw[0x4E] == 64);
    CHECK(engine.part(0).xg_raw[0x4F] == 0x7F);
    CHECK(engine.part(0).xg_raw[0x50] == 0x11);
    CHECK(engine.part(0).xg_raw[0x51] == 0);
    CHECK(engine.part(0).xg_raw[0x52] == 0);

    // A pair-less 09/01 still resets all six destinations to defaults.
    engine.sysex({0xF0, 0x7F, 0x7F, 0x09, 0x01, 0x00, 0xF7});
    CHECK(engine.part(0).xg_raw[0x4D] == 64);
    CHECK(engine.part(0).xg_raw[0x4E] == 64);
    CHECK(engine.part(0).xg_raw[0x4F] == 64);
    CHECK(engine.part(0).xg_raw[0x50] == 0);
    CHECK(engine.part(0).xg_raw[0x51] == 0);
    CHECK(engine.part(0).xg_raw[0x52] == 0);

    // 09/02 (poly-pressure destination form) is not handled by SGP2.OLD;
    // it must not alter the channel-pressure matrix.
    engine.sysex({0xF0, 0x7F, 0x7F, 0x09, 0x01, 0x00,
                  0x00, 0x58, 0x02, 0x7F, 0xF7});
    const auto before_0902 = engine.part(0).xg_raw;
    engine.sysex({0xF0, 0x7F, 0x7F, 0x09, 0x02, 0x00,
                  0x02, 0x00, 0xF7});
    CHECK(engine.part(0).xg_raw == before_0902);

    // 09/03: channel 0, AC2 controller 80 (0x50), pairs 3 and 2.
    engine.sysex({0xF0, 0x7F, 0x7F, 0x09, 0x03, 0x00, 0x50,
                  0x03, 0x11, 0x02, 0x22, 0xF7});
    CHECK(engine.part(0).xg_raw[0x60] == 0x50);
    CHECK(engine.part(0).xg_raw[0x61] == 64);
    CHECK(engine.part(0).xg_raw[0x62] == 64);
    CHECK(engine.part(0).xg_raw[0x63] == 0x22);
    CHECK(engine.part(0).xg_raw[0x64] == 0x11);
    CHECK(engine.part(0).xg_raw[0x65] == 0);
    CHECK(engine.part(0).xg_raw[0x66] == 0);

    // 0A/01: every cc/vv pair is applied (last value wins); unsupported
    // selectors are ignored. Set part mode 2 so the drum override applies.
    engine.sysex({0xF0, 0x43, 0x10, 0x4C, 0x08, 0x00, 0x07, 0x02, 0xF7});
    CHECK(engine.part(0).part_mode == 2);
    engine.sysex({0xF0, 0x7F, 0x7F, 0x0A, 0x01, 0x00, 60,
                  0x07, 0x11, 0x0A, 0x22, 0x01, 0x7F,
                  0x07, 0x33, 0xF7});
    CHECK(engine.drum_setup(60).level == 0x33);
    CHECK((engine.drum_setup(60).mask & (1u << 6)) != 0);
    CHECK(engine.drum_setup(60).pan == 0x22);
    CHECK((engine.drum_setup(60).mask & (1u << 7)) != 0);
}

TEST_CASE("NativeEngine lag_free_controllers gates rotation and dirty paths") {
    sxg::ParamTables params = sxg::parse_param_tables(
        sxg::embedded::param_tables, sxg::embedded::param_tables_size);
    sxg::StaticTables render = sxg::parse_static_tables(
        sxg::embedded::static_tables, sxg::embedded::static_tables_size);
    auto meta = sxg::Metadata::parse(
        make_native_melodic_split_metadata(0, 64, 64, 63));
    std::vector<uint8_t> wave(256, 0);
    auto engine = std::make_unique<sxg::NativeEngine>();
    engine->configure(params, render, wave, &meta);
    engine->set_sample_rate(44100);
    engine->set_lag_free_controllers(false);
    REQUIRE(engine->note_on(0, 60, 100, 0, 0, 0));
    auto* voice = engine->params().voices[0];
    REQUIRE(voice != nullptr);
    auto read_u32 = [voice](int off) {
        uint32_t value = 0;
        std::memcpy(&value, voice->bytes.data() + off, sizeof(value));
        return value;
    };

    const uint32_t gain_before = read_u32(244);
    engine->control_change(0, 11, 64);
    CHECK(read_u32(244) == gain_before);
    std::vector<int16_t> pcm(512 * 2, 0);
    bool gain_updated = false;
    for (int block = 0; block < 10; ++block) {
        engine->render_block(512, pcm.data());
        if (read_u32(244) != gain_before) {
            gain_updated = true;
            break;
        }
    }
    CHECK(gain_updated);

    const uint32_t pitch_before = read_u32(340);
    engine->pitch_bend(0, 0, 0x60);
    CHECK(read_u32(340) == pitch_before);
    engine->render_block(512, pcm.data());
    CHECK(read_u32(340) != pitch_before);

    // lag_free_controllers=true restores immediate updates and flushes any
    // deferred dirty refresh pending from the false path.
    const uint32_t pitch_second = read_u32(340);
    engine->pitch_bend(0, 0, 0x30);
    CHECK(read_u32(340) == pitch_second);
    engine->set_lag_free_controllers(true);
    CHECK(read_u32(340) != pitch_second);
    const uint32_t gain_second = read_u32(244);
    engine->control_change(0, 11, 127);
    CHECK(read_u32(244) != gain_second);
    const uint32_t pitch_third = read_u32(340);
    engine->pitch_bend(0, 0, 0x40);
    CHECK(read_u32(340) != pitch_third);
}

TEST_CASE("Variant metadata layouts resolve prevoices, elements and samples") {
    using sxg::RomLayout;
    for (RomLayout layout : {RomLayout::Sxg2018Ru, RomLayout::TyRus,
                             RomLayout::Vampire, RomLayout::Ymf724}) {
        const auto raw = make_variant_layout_metadata(layout);
        const auto meta = sxg::Metadata::parse(raw);
        CHECK(meta.layout == layout);
        CHECK_FALSE(meta.big_layout);
        CHECK_FALSE(meta.has_voice_map2);
        const bool wide = layout == RomLayout::TyRus ||
                          layout == RomLayout::Vampire;
        const int stride = wide ? 79 : 78;

        sxg::PreVoiceInfo pv;
        const uint8_t* pre = sxg::find_prevoice(meta, 1, 0, 0, 0, &pv);
        REQUIRE(pre != nullptr);
        CHECK(static_cast<size_t>(pre - meta.bytes.data()) ==
              meta.section_offsets[13] + 16);
        CHECK(pv.element_count == 2);
        CHECK(pv.element_stride == stride);
        CHECK(pv.count_is_elements == (layout == RomLayout::Vampire));
        CHECK(sxg::has_wide_pitch_trim(layout) == wide);
        CHECK(sxg::has_16bit_wave_index(layout) == wide);
        CHECK(sxg::has_big_sample_record(layout));
        CHECK(sxg::has_variant_pcm(layout));

        const uint8_t* e0 = sxg::prevoice_element(pv, 0);
        const uint8_t* e1 = sxg::prevoice_element(pv, 1);
        REQUIRE(e0 != nullptr);
        REQUIRE(e1 != nullptr);
        CHECK(e1 - e0 == stride);
        CHECK(sxg::prevoice_element(pv, 2) == nullptr);

        const auto* recs = meta.records.data();
        if (layout == RomLayout::Sxg2018Ru ||
            layout == RomLayout::Ymf724) {
            CHECK(e0[0] == 0);
            CHECK(e1[0] == 1);
            // Narrow pitch trim = element[76] | element[75] << 7.
            CHECK((static_cast<uint32_t>(e0[76]) |
                   (static_cast<uint32_t>(e0[75]) << 7)) == (2u | (1u << 7)));
            // RU/YmF selector 0 is a valid record-0 chain and scans key
            // splits until the record covering the requested note.
            CHECK(sxg::find_sample_record(meta, e0, 10) == &recs[0]);
            CHECK(sxg::find_sample_record(meta, e0, 60) == &recs[2]);
            CHECK(sxg::find_sample_record(meta, e1, 60) == &recs[2]);
        } else if (layout == RomLayout::TyRus) {
            CHECK((static_cast<uint16_t>(e0[0]) |
                   (static_cast<uint16_t>(e0[0x4E]) << 8)) == 261);
            CHECK(e1[0] == 6);
            // 16-bit wave index 261 must not truncate to 5 (unused) or 6.
            CHECK(sxg::find_sample_record(meta, e0, 30) == &recs[1]);
            CHECK(sxg::find_sample_record(meta, e0, 60) == &recs[2]);
            CHECK(sxg::find_sample_record(meta, e1, 60) == &recs[2]);
            CHECK((static_cast<uint32_t>(e0[75]) << 8 | e0[76]) ==
                  ((1u << 8) | 2u));
        } else {  // Vampire
            CHECK(e0[0] == 1);
            CHECK(e1[0] == 2);
            CHECK(sxg::find_sample_record(meta, e0, 30) == &recs[1]);
            CHECK(sxg::find_sample_record(meta, e0, 60) == &recs[2]);
            CHECK(sxg::find_sample_record(meta, e1, 60) == &recs[2]);
            // Vampire doubles the 32-bit sample anchor (16-bit frames).
            CHECK(recs[0].anchor == 64u);
            CHECK(recs[1].anchor == 128u);
            CHECK(recs[2].anchor == 192u);
        }
        if (layout != RomLayout::Vampire) {
            CHECK(recs[0].anchor == 32u);
        }
    }
}

TEST_CASE("Variant wave decode converts 8-bit and applies TyRUS polarity") {
    using sxg::RomLayout;
    std::vector<uint8_t> wave(160);
    for (size_t i = 0; i < wave.size(); ++i) {
        wave[i] = static_cast<uint8_t>((i * 7 + 3) & 0xFF);
    }
    for (RomLayout layout : {RomLayout::Sxg2018Ru, RomLayout::TyRus,
                             RomLayout::Vampire, RomLayout::Ymf724}) {
        const auto meta = sxg::Metadata::parse(
            make_variant_layout_metadata(layout));
        const bool vampire = layout == RomLayout::Vampire;
        const size_t range_start = vampire ? 124 : 60;
        const size_t range_end = vampire ? 136 : 72;
        const auto decoded = sxg::decode_wave(meta, wave, "auto");
        CHECK(decoded.effective_format == "variant-pcm");
        REQUIRE(decoded.bytes.size() == wave.size());
        const bool inverted = layout == RomLayout::TyRus;
        for (size_t i = 0; i < wave.size(); ++i) {
            bool inside = i >= range_start && i < range_end;
            if (inverted) {
                // Record 2 is also reachable (entry 6) and covers [92, 104).
                inside = inside || (i >= 92 && i < 104);
            }
            const uint8_t expected =
                inside ? static_cast<uint8_t>(wave[i] ^ (inverted ? 0xFF : 0))
                       : wave[i];
            REQUIRE(decoded.bytes[i] == expected);
        }
    }
    // Vampire 8-bit record flag: 8-bit samples are unsigned and need 0x80.
    auto raw = make_variant_layout_metadata(RomLayout::Vampire);
    const auto probe = sxg::Metadata::parse(raw);
    raw[probe.section_offsets[16] + 16 + 13] |= 0x80;
    const auto meta8 = sxg::Metadata::parse(raw);
    const auto decoded8 = sxg::decode_wave(meta8, wave, "auto");
    CHECK(decoded8.effective_format == "variant-pcm");
    // Vampire record 1 anchor 128 uses scale 1 when 8-bit:
    // start = 128 - 2 = 126, end = 128 + 4 = 132.
    for (size_t i = 0; i < wave.size(); ++i) {
        const bool inside = i >= 126 && i < 132;
        const uint8_t expected =
            inside ? static_cast<uint8_t>(wave[i] ^ 0x80) : wave[i];
        REQUIRE(decoded8.bytes[i] == expected);
    }
}

TEST_CASE("Variant WaveBank move and in-place load match stage-1 decode") {
    using sxg::RomLayout;
    std::vector<uint8_t> wave(160);
    for (size_t i = 0; i < wave.size(); ++i) {
        wave[i] = static_cast<uint8_t>((i * 7 + 3) & 0xFF);
    }
    auto check_bank = [&](const sxg::Metadata& meta) {
        const auto decoded = sxg::decode_wave(meta, wave, "auto");
        const auto expected =
            sxg::decode_plain_from_stage1(meta, decoded.bytes);
        auto moved_wave = wave;
        auto moved_bank = sxg::bank::WaveBank::from_sygx50(
            meta, std::move(moved_wave));
        CHECK(moved_bank.pcm.empty());
        REQUIRE(moved_bank.stage1_size() == expected.size());
        CHECK(std::equal(expected.begin(), expected.end(),
                         moved_bank.stage1_data()));

        auto inplace_wave = wave;
        auto view_bank = sxg::bank::WaveBank::from_sygx50_variant_in_place(
            meta, inplace_wave.data(), inplace_wave.size());
        REQUIRE(view_bank.stage1_size() == expected.size());
        CHECK(view_bank.stage1_data() == inplace_wave.data());
        CHECK(std::equal(expected.begin(), expected.end(),
                         view_bank.stage1_data()));
        CHECK(inplace_wave == expected);
        CHECK(view_bank.samples.size() == moved_bank.samples.size());
    };
    for (RomLayout layout : {RomLayout::Sxg2018Ru, RomLayout::TyRus,
                             RomLayout::Vampire, RomLayout::Ymf724}) {
        check_bank(sxg::Metadata::parse(make_variant_layout_metadata(layout)));
    }
    auto raw = make_variant_layout_metadata(RomLayout::Vampire);
    const auto probe = sxg::Metadata::parse(raw);
    raw[probe.section_offsets[16] + 16 + 13] |= 0x80;
    check_bank(sxg::Metadata::parse(raw));
}

TEST_CASE("Chunked variant WaveBank load and render match contiguous") {
    using sxg::RomLayout;
    std::vector<uint8_t> wave(512);
    for (size_t i = 0; i < wave.size(); ++i) {
        wave[i] = static_cast<uint8_t>((i * 7 + 3) & 0xFF);
    }
    const auto path = std::filesystem::temp_directory_path() /
                      "sxg_variant_chunked_wave_test.bin";
    sxg::write_file(path.string(), wave);
    struct TempFile {
        std::filesystem::path path;
        ~TempFile() {
            std::error_code ec;
            std::filesystem::remove(path, ec);
        }
    } cleanup{path};

    auto make_meta = [&](RomLayout layout, bool vampire_8bit) {
        auto raw = make_variant_layout_metadata(layout);
        if (vampire_8bit) {
            const auto probe = sxg::Metadata::parse(raw);
            raw[probe.section_offsets[16] + 16 + 13] |= 0x80;
        }
        return sxg::Metadata::parse(raw);
    };
    for (RomLayout layout : {RomLayout::Sxg2018Ru, RomLayout::TyRus,
                             RomLayout::Vampire, RomLayout::Ymf724}) {
        for (bool vampire_8bit : {false, true}) {
            if (vampire_8bit && layout != RomLayout::Vampire) continue;
            const auto meta = make_meta(layout, vampire_8bit);
            const auto decoded = sxg::decode_wave(meta, wave, "auto");
            const auto expected =
                sxg::decode_plain_from_stage1(meta, decoded.bytes);
            auto contiguous = sxg::bank::WaveBank::from_sygx50(meta, wave);
            REQUIRE(contiguous.stage1_size() == expected.size());
            for (size_t chunk_size : {size_t{16}, size_t{64}, size_t{256}}) {
                auto bank = sxg::bank::WaveBank::from_sygx50_variant_file(
                    meta, path.string(), nullptr, chunk_size);
                REQUIRE(bank.has_chunked_stage1());
                CHECK(bank.stage1_data() == nullptr);
                REQUIRE(bank.stage1_size() == expected.size());
                std::vector<uint8_t> got;
                got.reserve(expected.size());
                for (const auto& chunk : bank.stage1_chunks) {
                    const size_t take = std::min(
                        chunk_size, expected.size() - got.size());
                    got.insert(got.end(), chunk.begin(), chunk.begin() + take);
                }
                CHECK(got == expected);
                for (size_t i = 0; i + 1 < bank.stage1_chunks.size(); ++i) {
                    CHECK(bank.stage1_chunks[i][chunk_size] ==
                          bank.stage1_chunks[i + 1][0]);
                }
            }
        }
    }

    const auto meta = make_meta(RomLayout::Vampire, false);
    auto contiguous = sxg::bank::WaveBank::from_sygx50(meta, wave);
    auto chunked = sxg::bank::WaveBank::from_sygx50_variant_file(
        meta, path.string(), nullptr, 16);
    sxg::ParamTables params = sxg::parse_param_tables(
        sxg::embedded::param_tables, sxg::embedded::param_tables_size);
    sxg::StaticTables render = sxg::parse_static_tables(
        sxg::embedded::static_tables, sxg::embedded::static_tables_size);
    auto render_with = [&](const sxg::bank::WaveBank& bank) {
        sxg::NativeEngine engine;
        engine.configure(params, render, bank, &meta);
        engine.set_sample_rate(44100);
        engine.control_change(0, 91, 0);
        engine.control_change(0, 93, 0);
        REQUIRE(engine.note_on(0, 60, 100, 0, 0, 0));
        std::vector<int16_t> pcm(4096 * 2);
        for (int block = 0; block < 8; ++block) {
            engine.render_block(512, pcm.data() + block * 512 * 2);
        }
        return pcm;
    };
    const auto contiguous_pcm = render_with(contiguous);
    const auto chunked_pcm = render_with(chunked);
    CHECK(contiguous_pcm == chunked_pcm);
    CHECK(std::any_of(contiguous_pcm.begin(), contiguous_pcm.end(),
                      [](int16_t sample) { return sample != 0; }));
}

TEST_CASE("Variant drum descriptors decode layout-specific fields") {
    using sxg::RomLayout;
    auto check = [](RomLayout layout, auto fill, uint32_t a, uint32_t b,
                    uint32_t anchor, uint8_t flags, uint8_t byte13,
                    uint8_t internal_index, uint8_t internal_value,
                    uint8_t other_index) {
        sxg::Metadata meta;
        meta.layout = layout;
        uint8_t d[32]{};
        fill(d);
        CHECK(sxg::is_internal_drum_descriptor(meta, d));
        d[other_index] = internal_value;  // unrelated byte must not matter
        CHECK(sxg::is_internal_drum_descriptor(meta, d));
        d[internal_index] = 0;
        CHECK_FALSE(sxg::is_internal_drum_descriptor(meta, d));
        d[internal_index] = internal_value;
        sxg::SampleRecord rec;
        sxg::decode_drum_sample_record(meta, d, rec);
        CHECK(rec.a_before == a);
        CHECK(rec.b_after == b);
        CHECK(rec.anchor == anchor);
        CHECK(rec.flags12 == flags);
        CHECK(rec.byte13 == byte13);
    };
    check(RomLayout::Classic, [](uint8_t* d) {
        d[16] = 0xFF;
        put_be16(d + 19, 100);
        put_be24(d + 21, 200);
        put_be24(d + 24, 300);
        d[27] = 0x80;
        d[28] = 7;
    }, 100, 200, 300, 0x80, 7, 16, 0xFF, 17);
    check(RomLayout::SxgBig, [](uint8_t* d) {
        d[17] = 0xFF;
        put_be24(d + 18, 10);
        put_be24(d + 21, 20);
        put_be32(d + 24, 0x80000100u);
        d[28] = 5;
    }, 10, 20, 0x100, 0x80, 5, 17, 0xFF, 16);
    check(RomLayout::Sxg2018Ru, [](uint8_t* d) {
        d[16] = 0xFF;
        put_be24(d + 19, 11);
        put_be16(d + 22, 22);
        put_be32(d + 24, 0x12345678u);
        d[28] = 3;
    }, 11, 22, 0x12345678u, 0, 3, 16, 0xFF, 17);
    check(RomLayout::TyRus, [](uint8_t* d) {
        d[16] = 0xFF;
        put_be24(d + 18, 12);
        put_be24(d + 21, 23);
        put_be24(d + 24, 0x010203u);
        d[28] = 4;
    }, 12, 23, 0x010203u, 0, 4, 16, 0xFF, 17);
    check(RomLayout::Vampire, [](uint8_t* d) {
        d[17] = 0xFF;
        put_be24(d + 18, 12);
        put_be24(d + 21, 23);
        put_be24(d + 24, 0x010203u);
        d[28] = 4;
    }, 12, 23, 0x020406u, 0, 4, 17, 0xFF, 16);
    check(RomLayout::Ymf724, [](uint8_t* d) {
        d[16] = 0xFF;
        put_be16(d + 19, 13);
        put_be16(d + 21, 24);
        put_be32(d + 23, 0x0A0B0C0Du);
        d[27] = 0x81;
        d[28] = 9;
    }, 13, 24, 0x0A0B0C0Du, 0x81, 9, 16, 0xFF, 17);
}

TEST_CASE("MAP2 appendix switches MU Native and MU Basic voice maps") {
    auto meta = sxg::Metadata::parse(make_map2_metadata(true));
    CHECK(meta.layout == sxg::RomLayout::SxgBig);
    CHECK(meta.has_voice_map2);
    CHECK(meta.has_voice_map_appendix);
    CHECK(meta.has_msb48_row);
    CHECK(meta.voice_map_default_basic);

    uint8_t byte = 0;
    REQUIRE(sxg::metadata_map_byte(meta, 8, 0, false, &byte));
    CHECK(byte == 1);  // native XG MSB 0 -> LSB map
    REQUIRE(sxg::metadata_map_byte(meta, 9, 0, false, &byte));
    CHECK(byte == 0);  // native row 0
    REQUIRE(sxg::metadata_map_byte(meta, 9, 0, true, &byte));
    CHECK(byte == 1);  // MU Basic row 1
    REQUIRE(sxg::metadata_map_byte(meta, 1, 0, false, &byte));
    CHECK(byte == 0);  // native drum kit block 0
    REQUIRE(sxg::metadata_map_byte(meta, 1, 0, true, &byte));
    CHECK(byte == 1);  // MU Basic drum kit block 1

    sxg::PreVoiceInfo native_info;
    sxg::PreVoiceInfo basic_info;
    const uint8_t* native_pre = sxg::find_prevoice(
        meta, 1, 0, 0, 0, &native_info, false);
    const uint8_t* basic_pre = sxg::find_prevoice(
        meta, 1, 0, 0, 0, &basic_info, true);
    REQUIRE(native_pre != nullptr);
    REQUIRE(basic_pre != nullptr);
    CHECK(native_info.base != basic_info.base);
    REQUIRE(sxg::prevoice_element(native_info, 0) != nullptr);
    REQUIRE(sxg::prevoice_element(basic_info, 0) != nullptr);
    CHECK(sxg::prevoice_element(native_info, 0)[0] == 0);
    CHECK(sxg::prevoice_element(basic_info, 0)[0] == 1);

    const sxg::ParamTables params = sxg::parse_param_tables(
        sxg::embedded::param_tables, sxg::embedded::param_tables_size);
    const sxg::StaticTables render = sxg::parse_static_tables(
        sxg::embedded::static_tables, sxg::embedded::static_tables_size);
    std::vector<uint8_t> wave(4096, 0);
    auto engine = std::make_unique<sxg::NativeEngine>();
    engine->configure(params, render, wave, &meta);
    CHECK(engine->has_mu_basic_voice_map());
    CHECK(engine->mu_basic_voice_map());  // MAP2 +4 default = Basic
    auto active_anchor = [&]() -> uint32_t {
        for (int i = 0; i < engine->polyphony(); ++i) {
            const uint32_t mask =
                engine->params().active_mask[static_cast<size_t>(i >> 5)];
            if ((mask & (1u << (i & 31))) == 0) continue;
            const auto* v = engine->params().voices[static_cast<size_t>(i)];
            if (v == nullptr) continue;
            uint32_t anchor = 0;
            std::memcpy(&anchor, v->bytes.data() + 328, sizeof(anchor));
            return anchor;
        }
        return 0;
    };
    REQUIRE(engine->note_on(0, 60, 100, 0, 0, 0));
    CHECK(active_anchor() == 0x300u);  // basic: wave 1 -> record 2
    engine->all_sound_off(0);
    engine->set_mu_basic_voice_map(false);
    REQUIRE(engine->note_on(0, 60, 100, 0, 0, 0));
    CHECK(active_anchor() == 0x200u);  // native: wave 0 -> record 1
    engine->all_sound_off(0);
    engine->set_mu_basic_voice_map(true);
    REQUIRE(engine->note_on(0, 60, 100, 0, 0, 0));
    CHECK(active_anchor() == 0x300u);

    auto native_default = sxg::Metadata::parse(make_map2_metadata(false));
    CHECK_FALSE(native_default.voice_map_default_basic);
    auto native_engine = std::make_unique<sxg::NativeEngine>();
    native_engine->configure(params, render, wave, &native_default);
    CHECK_FALSE(native_engine->mu_basic_voice_map());
}
