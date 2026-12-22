#include "sxg_reverb.hpp"

#include <cmath>

namespace sxg {

namespace {

inline int32_t tap(int32_t cursor, int32_t offset) {
    return (cursor + offset) & 0x7FFF;
}

inline float sum4(const float* buffer, int32_t cursor, int32_t a, int32_t b,
                  int32_t c, int32_t d) {
    float s = buffer[tap(cursor, a)];
    s = s + buffer[tap(cursor, b)];
    s = s + buffer[tap(cursor, c)];
    s = s + buffer[tap(cursor, d)];
    return s;
}

}  // namespace

// Initial values captured from the original driver's live reverb globals
// after the normal 4 MB / 44.1 kHz setup (command 30 wave load +
// command 14/0x1A reverb enable, before the first rendered block):
//   flt_CBBE4/CBBE8 and flt_CBC5C..CBDA4 -> the coefficients below;
//   dword_CBED8..CBED4 -> the tap offsets/cursor parameters below.
// These are the driver's startup defaults, not hand-tuned values.
void init_default_reverb_state(ReverbState& s) {
    s = ReverbState{};
    s.cbbe4 = 0.03125f;
    s.cbbe8 = 0.96875f;
    s.cbc6c = -1.25f;
    s.cbc70 = 1.25f;
    s.cbc74 = 0.982421875f;
    s.cbc78 = 0.3671875f;
    s.cbc7c = 0.375f;
    s.cbc80 = 0.259765625f;
    s.cbc84 = 0.0f;
    s.cbc5c = 0.658203125f;
    s.cbc60 = 0.341796875f;
    s.cbc64 = 1.6640625f;
    s.cbc68 = -0.6640625f;
    s.cbc98 = 0.69921875f;
    s.cbc9c = 0.30078125f;
    s.cbca0 = 1.703125f;
    s.cbca4 = -0.703125f;
    s.cbd1c = 0.3359375f;
    s.cbd20 = 0.3359375f;
    s.cbd24 = 0.150390625f;
    s.cbd28 = 0.357421875f;
    s.cbd2c = 0.357421875f;
    s.cbd30 = 0.142578125f;
    s.cbd40 = 0.375f;
    s.cbd44 = 0.375f;
    s.cbd48 = 0.134765625f;
    s.cbd4c = 0.388671875f;
    s.cbd50 = 0.388671875f;
    s.cbd54 = 0.12890625f;
    s.cbc24 = 0.296875f;
    s.cbc28 = 0.60546875f;
    s.cbc38 = 0.296875f;
    s.cbc3c = 0.60546875f;
    s.cbccc = 0.708984375f;
    s.cbcd0 = 0.291015625f;
    s.cbcd4 = 1.2109375f;
    s.cbcd8 = -0.5f;
    s.cbcfc = 0.703125f;
    s.cbd00 = 0.296875f;
    s.cbd04 = 1.2109375f;
    s.cbd08 = -0.5f;

    s.cbed8 = 18850;
    s.cbefc = 18427;
    s.cbee4 = 941;
    s.cbeec = 1988;
    s.cbef8 = 0;
    s.cbf0c = 1256;
    s.cbee8 = 7171;
    s.cbf28 = 11255;
    s.cbf3c = 8315;
    s.cbf34 = 3744;
    s.cbf30 = 14707;
    s.cbf38 = 17703;
    s.cbf44 = 15532;
    s.cbf40 = 12236;
    s.cbfb4 = 18847;
    s.cbeb8 = 6476;
    s.cbebc = 10887;
    s.cbec0 = 14013;
    s.cbec4 = 16693;
    s.cbf00 = 2743;
    s.cbf18 = 2233;
    s.cbec8 = 6744;
    s.cbecc = 10556;
    s.cbed0 = 14100;
    s.cbed4 = 16573;
    s.cbf14 = 3434;
    s.cbf2c = 2914;
}

void render_reverb_kernel(float* ring, int frames, void* context) {
    if (context != nullptr) {
        render_reverb_216f4(ring, frames, *static_cast<ReverbState*>(context));
    }
}

void render_reverb_216f4(float* ring, int frames, ReverbState& s) {
    if (frames == 0 || s.buffer == nullptr) {
        return;
    }
    float* sample = ring + 2048;  // slice1, interleaved stereo pairs
    int32_t cursor = s.cursor & 0xFFFF;
    for (int frame = 0; frame < frames; ++frame) {
        const float in = sample[0];
        const float old_r = s.cbfc8;
        sample[0] = s.cbfc4;
        sample[1] = old_r;

        // Mono reverb input history and early all-pass stages.
        const float p_cbc6c_cbfb8 = s.cbc6c * s.cbfb8;
        s.cbfb8 = in;
        const float p_cbc74_cbfbc = s.cbc74 * s.cbfbc;
        const float p_cbc70_in = s.cbc70 * in;
        const float v9 = p_cbc74_cbfbc + (p_cbc70_in + p_cbc6c_cbfb8);
        const float p_cbc78_cbfbc = s.cbc78 * s.cbfbc;
        const float p_cbc7c_v9 = s.cbc7c * v9;
        s.cbfbc = v9;
        const float p_cbc80_cbfc0 = s.cbc80 * s.cbfc0;
        const float v11 = p_cbc80_cbfc0 + (p_cbc7c_v9 + p_cbc78_cbfbc);
        s.cbfc0 = v11;

        const int32_t idx_delay = tap(cursor, s.cbed8);
        const float v13 = s.buffer[idx_delay];
        s.buffer[tap(cursor, s.cbefc)] = v13 * s.cbc84 + v11;

        const int32_t v14 = tap(cursor, s.cbee4);
        const int32_t v15 = tap(cursor, s.cbeec);
        const float b14 = s.buffer[v14];
        const float b15 = s.buffer[v15];
        const float v16 = s.cbc68 * v13 + s.cbc64 * b14;
        const float v17 = s.cbca4 * v16;
        const float v18 = v16 * s.cbc9c + s.cbc98 * b15;
        const float v19 = v17 + s.cbca0 * b15;
        const int32_t v20 = tap(cursor, s.cbf0c);
        s.buffer[tap(cursor, s.cbef8)] = v13 * s.cbc60 + s.cbc5c * b14;
        s.buffer[v20] = v18;

        const float v21 = s.cbfcc * s.cbd1c;
        const float v22 = s.buffer[tap(cursor, s.cbee8)];
        s.cbfcc = v22;
        const float v23 = s.cbd24 * v19 + v21 + v22 * s.cbd20;
        const float v24 = s.cbfd0 * s.cbd28;
        const float v25 = s.buffer[tap(cursor, s.cbf28)];
        s.cbfd0 = v25;
        const int32_t v26 = tap(cursor, s.cbf3c);
        s.buffer[tap(cursor, s.cbf34)] = s.cbd30 * v19 + v24 + v25 * s.cbd2c;
        s.buffer[v26] = v23;

        const float v27 = s.cbfd4 * s.cbd40;
        const float v28 = s.buffer[tap(cursor, s.cbf30)];
        s.cbfd4 = v28;
        const float v29 = s.cbd48 * v19 + v27 + v28 * s.cbd44;
        const float v30 = s.cbfd8 * s.cbd4c;
        const float v31 = s.buffer[tap(cursor, s.cbf38)];
        s.cbfd8 = v31;
        const int32_t v32 = tap(cursor, s.cbf44);
        s.buffer[tap(cursor, s.cbf40)] = v19 * s.cbd54 + v30 + v31 * s.cbd50;
        s.buffer[v32] = v29;

        const int32_t v33 = tap(cursor, s.cbfb4);
        const float b33 = s.buffer[v33];
        const float v34 = s.cbc38 * b33;
        const float v35 = s.cbc24 * b33 +
                          sum4(s.buffer, cursor, s.cbeb8, s.cbebc, s.cbec0,
                               s.cbec4) *
                              s.cbc28;
        const int32_t v36 = tap(cursor, s.cbf00);
        const float b36 = s.buffer[v36];
        const float v37 = s.cbccc * b36;
        s.cbfc4 = (s.cbcd8 * v35 + s.cbcd4 * b36) * s.cc064;
        s.buffer[tap(cursor, s.cbf18)] = v35 * s.cbcd0 + v37;

        const float v38 = v34 +
                          sum4(s.buffer, cursor, s.cbec8, s.cbecc, s.cbed0,
                               s.cbed4) *
                              s.cbc3c;
        const int32_t v39 = tap(cursor, s.cbf14);
        const float b39 = s.buffer[v39];
        const float v40 = s.cbcfc * b39;
        s.cbfc8 = (s.cbd08 * v38 + s.cbd04 * b39) * s.cc064;
        s.buffer[tap(cursor, s.cbf2c)] = v38 * s.cbd00 + v40;

        const float v41 = s.cc064 * s.cbbe8 + s.cbbe4;
        s.cc064 = (v41 >= 1.0f) ? 1.0f : v41;
        sample += 2;
        cursor = (cursor - 1) & 0x7FFF;
    }
    s.cursor = cursor;
}

}  // namespace sxg
