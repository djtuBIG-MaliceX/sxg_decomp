#include <catch2/catch_test_macros.hpp>

#include "sxg_effect_driver.hpp"
#include "sxg_effect_mode2.hpp"
#include "sxg_engine.hpp"

#include <cstdint>
#include <vector>

namespace {

std::vector<uint8_t> gs_param(uint32_t address,
                              std::initializer_list<uint8_t> data) {
    std::vector<uint8_t> body = {
        0x41, 0x10, 0x42, 0x12,
        static_cast<uint8_t>((address >> 16) & 0x7F),
        static_cast<uint8_t>((address >> 8) & 0x7F),
        static_cast<uint8_t>(address & 0x7F),
    };
    body.insert(body.end(), data.begin(), data.end());
    int sum = 0;
    for (uint8_t b : body) sum += b;
    const uint8_t checksum = static_cast<uint8_t>((-sum) & 0x7F);
    std::vector<uint8_t> out;
    out.push_back(0xF0);
    out.insert(out.end(), body.begin(), body.end());
    out.push_back(checksum);
    out.push_back(0xF7);
    return out;
}

std::vector<uint8_t> xg_param(uint32_t address,
                              std::initializer_list<uint8_t> data) {
    std::vector<uint8_t> out;
    out.push_back(0xF0);
    out.push_back(0x43);
    out.push_back(0x10);
    out.push_back(0x4C);
    out.push_back(static_cast<uint8_t>((address >> 16) & 0x7F));
    out.push_back(static_cast<uint8_t>((address >> 8) & 0x7F));
    out.push_back(static_cast<uint8_t>(address & 0x7F));
    out.insert(out.end(), data.begin(), data.end());
    out.push_back(0xF7);
    return out;
}

struct EffectTypeCase {
    uint8_t msb;
    uint8_t lsb;
    int internal;
};

}  // namespace

TEST_CASE("XG page-39 reverb types map to driver internal types", "[effect]") {
    sxg::NativeEngine engine;
    const EffectTypeCase cases[] = {
        {0x00, 0x00, 0}, {0x01, 0x00, 1}, {0x01, 0x01, 2},
        {0x02, 0x00, 3}, {0x02, 0x01, 4}, {0x02, 0x02, 5},
        {0x03, 0x00, 6}, {0x03, 0x01, 7}, {0x04, 0x00, 8},
        {0x10, 0x00, 9}, {0x11, 0x00, 10}, {0x13, 0x00, 12},
        {0x12, 0x00, 0}, {0x05, 0x00, 0},
    };
    for (const auto& c : cases) {
        engine.sysex(xg_param(0x020100, {c.msb, c.lsb}));
        CHECK(engine.xg_effect(0).internal_type == c.internal);
        CHECK(engine.xg_effect(0).active == (c.internal != 0));
        CHECK((engine.effects().kernel_slice1 != nullptr) == (c.internal != 0));
    }
}

TEST_CASE("XG page-39 chorus types map to driver internal types", "[effect]") {
    sxg::NativeEngine engine;
    const EffectTypeCase cases[] = {
        {0x00, 0x00, 0}, {0x01, 0x00, 0},
        {0x41, 0x00, 1}, {0x41, 0x01, 2}, {0x41, 0x02, 3},
        {0x41, 0x03, 0x0F}, {0x41, 0x07, 0x13}, {0x41, 0x08, 0x0C},
        {0x42, 0x00, 4}, {0x42, 0x01, 5}, {0x42, 0x02, 6},
        {0x42, 0x08, 0x0D},
        {0x43, 0x00, 7}, {0x43, 0x01, 8}, {0x43, 0x07, 0x14},
        {0x43, 0x08, 0x0E},
    };
    for (const auto& c : cases) {
        engine.sysex(xg_param(0x020120, {c.msb, c.lsb}));
        CHECK(engine.xg_effect(1).internal_type == c.internal);
        CHECK(engine.xg_effect(1).active == (c.internal != 0));
        CHECK((engine.effects().kernel_slice2 != nullptr) == (c.internal != 0));
    }
}

TEST_CASE("XG page-39 variation types map and wire driver kernels", "[effect]") {
    sxg::NativeEngine engine;
    struct VarCase {
        uint8_t msb;
        uint8_t lsb;
        int family;
        int index;
        bool active;
    };
    const VarCase cases[] = {
        {0x00, 0x00, 0, 0, false},
        {0x01, 0x00, 3, 1, true}, {0x01, 0x01, 3, 2, true},
        {0x02, 0x00, 3, 3, true}, {0x02, 0x01, 3, 4, true},
        {0x02, 0x02, 3, 5, true}, {0x03, 0x00, 3, 6, true},
        {0x03, 0x01, 3, 7, true}, {0x04, 0x00, 3, 8, true},
        {0x05, 0x00, 0, 14, true}, {0x06, 0x00, 0, 15, true},
        {0x07, 0x00, 0, 16, true}, {0x08, 0x00, 0, 17, true},
        {0x09, 0x00, 2, 1, true}, {0x09, 0x01, 2, 2, true},
        {0x0A, 0x00, 2, 3, true}, {0x0B, 0x00, 2, 4, true},
        {0x14, 0x00, 3, 10, true}, {0x14, 0x01, 3, 11, true},
        {0x14, 0x02, 3, 12, true},
        {0x40, 0x00, 0, 1, true}, {0x4F, 0x00, 0, 1, true},
        {0x41, 0x00, 0, 2, true}, {0x41, 0x01, 0, 3, true},
        {0x41, 0x02, 0, 4, true}, {0x41, 0x08, 0, 20, true},
        {0x42, 0x00, 0, 5, true}, {0x42, 0x01, 0, 6, true},
        {0x42, 0x02, 0, 7, true}, {0x42, 0x08, 0, 21, true},
        {0x43, 0x00, 0, 8, true}, {0x43, 0x01, 0, 9, true},
        {0x43, 0x08, 0, 22, true},
        {0x44, 0x00, 0, 10, true}, {0x45, 0x00, 0, 11, true},
        {0x46, 0x00, 0, 12, true}, {0x47, 0x00, 0, 13, true},
        {0x48, 0x00, 1, 1, true}, {0x48, 0x08, 1, 2, true},
        {0x49, 0x00, 2, 5, true}, {0x4A, 0x00, 2, 6, true},
        {0x4B, 0x00, 2, 7, true}, {0x4C, 0x00, 2, 8, true},
        {0x4D, 0x00, 0, 19, true}, {0x4E, 0x00, 3, 9, true},
    };
    for (const auto& c : cases) {
        engine.sysex(xg_param(0x020140, {c.msb, c.lsb}));
        CHECK(engine.xg_effect(2).var_family == c.family);
        CHECK(engine.xg_effect(2).var_index == c.index);
        CHECK(engine.xg_effect(2).active == c.active);
        if (c.active) {
            CHECK(engine.effects().kernel_slice3 != nullptr);
        }
    }
}

TEST_CASE("Variation parameter ranges follow the driver tables", "[effect]") {
    sxg::NativeEngine engine;

    // 2-band EQ stereo (family 0 index 19) parameter 1 is EQ Low Frequency
    // with the driver's 8..40 table range.
    engine.sysex(xg_param(0x020140, {0x4D, 0x00}));
    engine.sysex(xg_param(0x020142, {0x00, 0x7F}));  // request 127
    CHECK(engine.xg_effect(2).params[0] == 40);
    engine.sysex(xg_param(0x020142, {0x00, 0x00}));  // request 0
    CHECK(engine.xg_effect(2).params[0] == 8);

    // Delay L,C,R (family 0 index 14) parameter 1 is a 14-bit delay value
    // clamped to the driver table's 1..7200 range.
    engine.sysex(xg_param(0x020140, {0x05, 0x00}));
    engine.sysex(xg_param(0x020142, {0x7F, 0x7F}));
    CHECK(engine.xg_effect(2).params[0] == 7200);
    engine.sysex(xg_param(0x020142, {0x00, 0x00}));
    CHECK(engine.xg_effect(2).params[0] == 1);

    // Reverb HALL1 reverb time is 0..69.
    engine.sysex(xg_param(0x020100, {0x01, 0x00}));
    engine.sysex(xg_param(0x020102, {0x7F}));
    CHECK(engine.xg_effect(0).params[0] == 69);

    // Chorus type 41/08 (internal 12) uses the long-delay table; feedback
    // (parameter 3) is clamped to 1..127.
    engine.sysex(xg_param(0x020120, {0x41, 0x08}));
    engine.sysex(xg_param(0x020124, {0x00}));
    CHECK(engine.xg_effect(1).params[2] == 1);

    // THRU (0x40/00) has no valid parameter writes.
    engine.sysex(xg_param(0x020140, {0x40, 0x00}));
    engine.sysex(xg_param(0x020142, {0x00, 0x40}));
    CHECK(engine.xg_effect(2).params[0] == 0);
}

TEST_CASE("GS effect block maps macros and edits into driver state", "[effect]") {
    sxg::NativeEngine engine;
    engine.sysex(gs_param(0x40007F, {0x00}));  // GS Reset
    CHECK(engine.xg_effect(0).internal_type == 2);
    CHECK(engine.xg_effect(0).params[0] == 18);
    CHECK(engine.xg_effect(0).params[4] == 49);
    CHECK(engine.xg_effect(1).internal_type == 1);
    CHECK(engine.xg_effect(1).params[0] == 6);
    CHECK(engine.xg_effect(1).params[3] == 106);

    engine.sysex(gs_param(0x400130, {0x00}));  // reverb macro 0
    CHECK(engine.xg_effect(0).internal_type == 3);
    CHECK(engine.xg_effect(0).params[0] == 16);
    CHECK(engine.xg_effect(0).params[4] == 48);
    CHECK(engine.xg_effect(0).params[12] == 53);

    engine.sysex(gs_param(0x400131, {0x01}));  // reverb character 1
    CHECK(engine.xg_effect(0).internal_type == 4);
    CHECK(engine.xg_effect(0).params[0] == 18);
    CHECK(engine.xg_effect(0).params[4] == 54);

    engine.sysex(gs_param(0x400132, {0x10}));  // reverb pre-LPF
    CHECK(engine.xg_effect(0).params[4] == 43);
    engine.sysex(gs_param(0x400134, {0x20}));  // reverb time
    CHECK(engine.xg_effect(0).params[0] == 9);

    const uint16_t feedback_before = engine.xg_effect(0).params[14];
    engine.sysex(gs_param(0x400135, {0x60}));  // ignored feedback
    CHECK(engine.xg_effect(0).params[14] == feedback_before);

    engine.sysex(gs_param(0x400138, {0x04}));  // chorus macro 4
    CHECK(engine.xg_effect(1).internal_type == 1);
    CHECK(engine.xg_effect(1).params[0] == 5);
    CHECK(engine.xg_effect(1).params[1] == 32);
    CHECK(engine.xg_effect(1).params[2] == 96);
    CHECK(engine.xg_effect(1).params[3] == 127);

    engine.sysex(gs_param(0x40013B, {0x64}));  // feedback
    CHECK(engine.xg_effect(1).params[2] == 114);
    engine.sysex(gs_param(0x40013C, {0x64}));  // delay
    CHECK(engine.xg_effect(1).params[3] == 100);
    engine.sysex(gs_param(0x40013D, {0x20}));  // rate
    CHECK(engine.xg_effect(1).params[0] == 85);
    engine.sysex(gs_param(0x40013E, {0x20}));  // depth
    CHECK(engine.xg_effect(1).params[1] == 42);
    engine.sysex(gs_param(0x400139, {0x20}));  // ignored pre-LPF
    CHECK(engine.xg_effect(1).params[4] == 0);
}

TEST_CASE("Insertion routing applies immediately and smooths runtime edits",
          "[effect]") {
    sxg::EffectDriver driver;
    driver.reset(3);
    driver.apply_insertion_routing(100, 127, 64, 40, 0, 127);
    CHECK(driver.get_applied_word(24) == 235);
    CHECK(driver.get_applied_word(15) == 235);
    CHECK(driver.get_applied_word(20) == 26);
    CHECK(driver.get_applied_word(21) == 26);
    CHECK(driver.get_applied_word(3) == 0);
    CHECK(driver.get_applied_word(6) == 0);

    driver.set_insertion_routing_targets(40, 127, 64, 40, 0, 127);
    CHECK(driver.step_insertion_routing());
    CHECK(driver.get_applied_word(24) == 227);
    CHECK(driver.get_applied_word(15) == 227);
    for (int i = 0; i < 40; ++i) {
        if (!driver.step_insertion_routing()) break;
    }
    CHECK(driver.get_applied_word(24) == 38);
    CHECK(driver.get_applied_word(15) == 38);
    CHECK_FALSE(driver.step_insertion_routing());
}

TEST_CASE("System variation routing ramps targets through drain smoothing",
          "[effect]") {
    sxg::EffectDriver driver;
    driver.reset(3);
    driver.set_effect3_param(5, 64);  // variation pan
    driver.set_effect3_param(6, 64);  // variation return
    driver.set_effect3_param(7, 0);   // send to reverb
    driver.set_effect3_param(8, 0);   // send to chorus
    const uint16_t before = driver.get_applied_word(24);
    driver.set_effect3_param(9, 1);   // system connection
    CHECK(driver.get_applied_word(24) == before);
    CHECK(driver.step_insertion_routing());
    bool changed = false;
    for (int i = 0; i < 60; ++i) {
        changed = driver.step_insertion_routing() || changed;
    }
    CHECK(driver.get_applied_word(24) == 182);
    CHECK(driver.get_applied_word(15) == 182);
    CHECK(changed);
}

TEST_CASE("EffectDriver exposes driver parameter clamps and defaults", "[effect]") {
    sxg::EffectDriver driver;
    driver.reset(3);

    // Variation 2-band EQ: parameter 0 (EQ Low Frequency) range 8..40.
    driver.set_variation_type(0, 19);
    CHECK(driver.get_param(2, 0) >= 8);
    CHECK(driver.get_param(2, 0) <= 40);
    int value = 127;
    REQUIRE(driver.clamp_param(2, 0, value));
    CHECK(value == 40);
    value = 0;
    REQUIRE(driver.clamp_param(2, 0, value));
    CHECK(value == 8);

    // Internal family 0 index 0x12 has no driver parameter table; writes
    // are rejected while family 2 index 8 (3-band EQ mono) accepts them.
    driver.set_variation_type(0, 0x12);
    value = 1;
    CHECK_FALSE(driver.clamp_param(2, 0, value));
    driver.set_variation_type(2, 8);
    value = 0;
    REQUIRE(driver.clamp_param(2, 0, value));
    CHECK(value == 52);

    // Reverb type 9 (WHITE ROOM) defaults to its 16 driver template words.
    driver.set_reverb_type(9);
    CHECK(driver.get_param(0, 0) != 0);
    CHECK(driver.reverb_type() == 9);
    driver.set_chorus_type(12);
    CHECK(driver.chorus_type() == 12);
}

TEST_CASE("Mode-2 reverb startup fade and silent-chunk gate match the driver",
          "[effect]") {
    sxg::EffectDriver driver;
    driver.reset(3);
    driver.start_mode2_smoothing_words();
    CHECK(driver.get_applied_word(17) == 0x3FC);
    for (int i = 0; i < 5; ++i) {
        CHECK(driver.step_mode2_smoothing_words());
    }
    CHECK(driver.get_applied_word(17) == 0x3E8);  // 0x3FC - 5*4

    sxg::mode2::Mode2ChainState chain;
    sxg::mode2::init_default_hall1(chain);
    std::vector<float> ring(4u * 2048u, 0.0f);

    // Silent chunks must not invoke the reverb kernel or advance its cursor.
    chain.process_float_ring(ring.data(), 384);
    CHECK(chain.reverb.cursor == 0);

    // A nonzero reverb-send chunk starts the kernel; the mode-2 dry slice
    // carries the driver's sign inversion.
    ring[0] = 10.0f;
    ring[1] = 10.0f;
    ring[2048] = 10.0f;
    ring[2049] = 10.0f;
    chain.process_float_ring(ring.data(), 384);
    CHECK(chain.reverb.cursor != 0);
    CHECK(ring[0] < 0.0f);
}

TEST_CASE("Mode-2 chorus and variation dispatch covers all ported kernels",
          "[effect]") {
    sxg::mode2::Mode2ChainState chain;
    sxg::mode2::init_default_hall1(chain);

    for (int type : {1, 2, 3, 7, 8, 0x0C, 0x0E, 0x0F, 0x10, 0x11, 0x12,
                     0x13, 0x14}) {
        CHECK(sxg::mode2::select_mode2_chorus_kernel(chain, type));
        CHECK(chain.chorus_kernel != nullptr);
    }
    for (int type : {4, 5, 6, 0x0D}) {
        CHECK(sxg::mode2::select_mode2_chorus_kernel(chain, type));
        CHECK(chain.chorus_kernel != nullptr);
    }
    CHECK_FALSE(sxg::mode2::select_mode2_chorus_kernel(chain, 0));
    CHECK_FALSE(sxg::mode2::select_mode2_chorus_kernel(chain, 9));

    struct VariationCase {
        int family;
        int index;
    };
    const VariationCase variation_cases[] = {
        {0, 1}, {0, 2}, {0, 3}, {0, 4}, {0, 5}, {0, 6}, {0, 7}, {0, 8},
        {0, 9}, {0, 0x0A}, {0, 0x0B}, {0, 0x0C}, {0, 0x0D}, {0, 0x0E},
        {0, 0x0F}, {0, 0x10}, {0, 0x11}, {0, 0x13}, {0, 0x14}, {0, 0x15},
        {0, 0x16}, {1, 1}, {1, 2}, {2, 1}, {2, 2}, {2, 3}, {2, 4},
        {2, 5}, {2, 6}, {2, 7}, {2, 8}, {3, 1}, {3, 2}, {3, 3}, {3, 4},
        {3, 5}, {3, 6}, {3, 7}, {3, 8}, {3, 9}, {3, 0x0A}, {3, 0x0B},
        {3, 0x0C},
    };
    for (const auto& c : variation_cases) {
        CHECK(sxg::mode2::select_mode2_variation_kernel(chain, c.family,
                                                       c.index));
        CHECK(chain.variation_kernel != nullptr);
    }
    CHECK_FALSE(sxg::mode2::select_mode2_variation_kernel(chain, 0, 0));
    CHECK_FALSE(sxg::mode2::select_mode2_variation_kernel(chain, 1, 3));
    CHECK_FALSE(sxg::mode2::select_mode2_variation_kernel(chain, 2, 9));
    CHECK_FALSE(sxg::mode2::select_mode2_variation_kernel(chain, 3, 0x0D));
}

TEST_CASE("Mode-2 full chain runs ported chorus and variation kernels",
          "[effect]") {
    sxg::EffectDriver driver;
    driver.reset(3);
    driver.set_chorus_type(8);
    driver.set_variation_type(0, 2);
    sxg::mode2::Mode2ChainState chain;
    REQUIRE(sxg::mode2::seed_from_driver(chain.coeff, driver));
    chain.coeff.disable_mask = 0;
    CHECK(sxg::mode2::select_mode2_chorus_kernel(chain, 8));
    CHECK(sxg::mode2::select_mode2_variation_kernel(chain, 0, 2));
    chain.reset_state();

    std::vector<float> ring(4u * 2048u, 0.0f);
    for (int i = 0; i < 24; ++i) {
        const float v = (i & 1) ? 500.0f : -500.0f;
        ring[4096u + static_cast<size_t>(i)] = v;
        ring[6144u + static_cast<size_t>(i)] = v * 0.5f;
    }
    chain.process_float_ring(ring.data(), 12);
    bool chorus_ring_used = false;
    for (std::uint8_t b : chain.runtime.chorus_ring) {
        if (b != 0) {
            chorus_ring_used = true;
            break;
        }
    }
    bool variation_ring_used = false;
    for (std::uint8_t b : chain.runtime.variation_ring) {
        if (b != 0) {
            variation_ring_used = true;
            break;
        }
    }
    CHECK(chorus_ring_used);
    CHECK(variation_ring_used);
}
