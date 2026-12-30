#include <catch2/catch_test_macros.hpp>

#include "sxg_plugin_router.hpp"
#include "sxg_pvl_engine.hpp"
#include "sxg_sg_engine.hpp"

#include <algorithm>
#include <array>
#include <cstdint>
#include <cstring>
#include <utility>
#include <vector>

namespace {

uint32_t fnv16(const int16_t* samples, int count) {
    uint32_t hash = 2166136261u;
    for (int i = 0; i < count; ++i) {
        hash ^= static_cast<uint16_t>(samples[i]);
        hash *= 16777619u;
    }
    return hash;
}

}  // namespace

TEST_CASE("PVL engine matches reference note sequence", "[pvl]") {
    sxg::PvlEngine engine;
    engine.load("");
    engine.initialize(1, 44100);
    std::vector<int16_t> planes(4 * 4096);
    auto render = [&](int index) {
        std::fill(planes.begin(), planes.end(), int16_t{0});
        engine.render(planes.data(), planes.data() + 4096,
                      planes.data() + 8192, planes.data() + 12288, 256);
        return index;
    };
    engine.send_short(0xB2, 0, 81);
    engine.send_short(0xB2, 32, 112);
    engine.send_short(0xC2, 21, 0);
    engine.send_long({0xF0, 0x43, 0x10, 0x4C, 0x70, 0x00, 0x00, 0x02, 0xF7});
    render(0);
    engine.send_short(0x92, 69, 100);
    int peak0 = 0;
    int nz0 = 0;
    uint32_t hash0 = 0;
    uint32_t hash1 = 0;
    int peak7 = 0;
    int nz7 = 0;
    for (int i = 1; i <= 8; ++i) {
        render(i);
        int peak = 0;
        int nz = 0;
        for (int s = 0; s < 512; ++s) {
            const int v = planes[static_cast<size_t>(s)];
            if (v != 0) ++nz;
            peak = std::max(peak, v < 0 ? -v : v);
        }
        if (i == 1) {
            peak0 = peak;
            nz0 = nz;
            hash0 = fnv16(planes.data(), 512);
            hash1 = fnv16(planes.data() + 4096, 512);
        }
        if (i == 8) {
            peak7 = peak;
            nz7 = nz;
        }
    }
    CHECK(peak0 == 2);
    CHECK(nz0 == 158);
    CHECK(peak7 == 317);
    CHECK(nz7 == 510);
#if defined(__SSE__) || defined(_M_X64) || defined(_M_IX86_FP)
    CHECK(hash0 == 0x859D8EAFu);
    CHECK(hash1 == 0x249990A9u);
    CHECK(fnv16(planes.data(), 512) == 0x5AD026DBu);
    CHECK(fnv16(planes.data() + 4096, 512) == 0x0FEC7545u);
#else
    (void)hash0;
    (void)hash1;
#endif
}

TEST_CASE("SG engine renders a configured note", "[sg]") {
    sxg::SgEngine engine;
    engine.load("");
    engine.initialize(44100);
    engine.send_long(
        {0xF0, 0x43, 0x10, 0x5D, 0x50, 0x00, 0x42, 0x00, 0xF7});
    engine.send_short(0x90, 60, 100);

    std::vector<int16_t> planes(4 * 4096);
    int64_t energy = 0;
    for (int block = 0; block < 8; ++block) {
        std::fill(planes.begin(), planes.end(), int16_t{0});
        engine.render(planes.data(), planes.data() + 4096,
                      planes.data() + 8192, planes.data() + 12288, 256);
        for (int s = 0; s < 512; ++s) {
            energy += std::abs(static_cast<int>(planes[static_cast<size_t>(s)]));
        }
    }
    CHECK(energy > 0);
}

TEST_CASE("PluginRouter keeps VL parts alive at a non-44.1 kHz host rate",
          "[plugin_router]") {
    // Hosts (VST/CLAP) run at rates like 48 kHz while the PVL cores stay on
    // 44.1 kHz; render_bus resamples, and the converted planes must keep both
    // the host's frame count and the level of the native 44.1 kHz bus.
    auto feed_vl_note = [](sxg::PluginRouter& router) {
        auto base_short = [](uint8_t, uint8_t, uint8_t) {};
        auto base_long = [](const std::vector<uint8_t>&) {};
        const uint8_t channel = 2;
        router.process_short(static_cast<uint8_t>(0xB0 | channel), 0, 81,
                             base_short);
        router.process_short(static_cast<uint8_t>(0xB0 | channel), 32, 112,
                             base_short);
        router.process_short(static_cast<uint8_t>(0xC0 | channel), 21, 0,
                             base_short);
        router.process_long({0xF0, 0x43, 0x10, 0x4C, 0x70, 0x00, 0x02,
                             channel, 0xF7},
                            base_long);
        router.process_short(static_cast<uint8_t>(0x90 | channel), 69, 127,
                             base_short);
    };

    double mean_abs[2] = {0.0, 0.0};
    const int host_rates[2] = {44100, 48000};
    for (int variant = 0; variant < 2; ++variant) {
        sxg::PluginRouter::Options options;
        options.pvl_enabled = true;
        options.pvl_polyphony = 8;
        options.rate_hz = 44100;
        options.output_rate_hz = host_rates[variant];
        sxg::PluginRouter router(options);
        router.initialize();
        REQUIRE(router.pvl_active());
        feed_vl_note(router);

        // Two seconds of host frames in host-sized blocks.
        const int block = 64;
        const int blocks = host_rates[variant] * 2 / block;
        double total = 0.0;
        int samples = 0;
        sxg::PluginBus bus;
        for (int i = 0; i < blocks; ++i) {
            router.render_bus(bus, block);
            REQUIRE(bus.frames == block);
            for (int s = 0; s < block * 2; ++s) {
                total += static_cast<double>(
                    std::abs(bus.plane[0][static_cast<size_t>(s)]));
                ++samples;
            }
        }
        mean_abs[variant] = total / static_cast<double>(samples);
    }

    CHECK(mean_abs[1] > 0.0);
    // Linear resampling cannot change the level of a sustained VL note by
    // more than a small factor; a stalled phase or dropped block shows up as
    // a collapse far below this window.
    CHECK(mean_abs[1] > mean_abs[0] * 0.5);
    CHECK(mean_abs[1] < mean_abs[0] * 2.0);
}

TEST_CASE("PluginRouter assigns VL voices and suppresses base notes",
          "[plugin_router]") {
    sxg::PluginRouter::Options options;
    options.pvl_enabled = true;
    options.pvl_polyphony = 8;
    options.rate_hz = 44100;
    sxg::PluginRouter router(options);
    router.initialize();
    REQUIRE(router.pvl_active());

    int base_note_ons = 0;
    auto base_short = [&](uint8_t status, uint8_t d1, uint8_t d2) {
        (void)d1;
        (void)d2;
        if ((status & 0xF0u) == 0x90u) {
            ++base_note_ons;
        }
    };
    auto base_long = [](const std::vector<uint8_t>&) {};

    const uint8_t channel = 2;
    router.process_short(static_cast<uint8_t>(0xB0 | channel), 0, 81,
                         base_short);
    router.process_short(static_cast<uint8_t>(0xB0 | channel), 32, 112,
                         base_short);
    router.process_short(static_cast<uint8_t>(0xC0 | channel), 21, 0,
                         base_short);
    for (uint8_t voice = 0; voice < 4; ++voice) {
        std::vector<uint8_t> assignment{0xF0, 0x43, 0x10, 0x4C, 0x70,
                                        0x00, voice, channel, 0xF7};
        router.process_long(assignment, base_long);
    }
    int base_before = base_note_ons;
    for (uint8_t note : {60, 64, 67, 72}) {
        router.process_short(static_cast<uint8_t>(0x90 | channel), note, 100,
                             base_short);
    }
    CHECK(base_note_ons == base_before);

    sxg::PluginBus bus;
    router.render_bus(bus, 1024);
    int64_t energy = 0;
    for (int i = 0; i < 1024 * 2; ++i) {
        energy += std::abs(bus.plane[0][static_cast<size_t>(i)]);
    }
    CHECK(energy != 0);

    // An XG All Parameter Reset must drop the old routing and let a fresh
    // assignment work.
    router.process_long({0xF0, 0x43, 0x10, 0x4C, 0x00, 0x00, 0x7F, 0x00, 0xF7},
                        base_long);
    router.process_short(static_cast<uint8_t>(0xB0 | channel), 0, 81,
                         base_short);
    router.process_short(static_cast<uint8_t>(0xB0 | channel), 32, 112,
                         base_short);
    router.process_short(static_cast<uint8_t>(0xC0 | channel), 21, 0,
                         base_short);
    for (uint8_t voice = 0; voice < 4; ++voice) {
        std::vector<uint8_t> assignment{0xF0, 0x43, 0x10, 0x4C, 0x70,
                                        0x00, voice, channel, 0xF7};
        router.process_long(assignment, base_long);
    }
    base_before = base_note_ons;
    router.process_short(static_cast<uint8_t>(0x90 | channel), 60, 100,
                         base_short);
    CHECK(base_note_ons == base_before);
    router.render_bus(bus, 512);
}

TEST_CASE("PluginRouter routes VL bank selected via XG SysEx identically",
          "[plugin_router]") {
    auto render_via = [](bool sysex_bank) {
        sxg::PluginRouter::Options options;
        options.pvl_enabled = true;
        options.pvl_polyphony = 8;
        options.rate_hz = 44100;
        sxg::PluginRouter router(options);
        router.initialize();
        REQUIRE(router.pvl_active());
        auto base_short = [](uint8_t, uint8_t, uint8_t) {};
        auto base_long = [](const std::vector<uint8_t>&) {};
        const uint8_t channel = 2;
        if (sysex_bank) {
            router.process_long(
                {0xF0, 0x43, 0x10, 0x4C, 0x08, 0x02, 0x01, 81, 0xF7},
                base_long);
            router.process_long(
                {0xF0, 0x43, 0x10, 0x4C, 0x08, 0x02, 0x02, 112, 0xF7},
                base_long);
            router.process_long(
                {0xF0, 0x43, 0x10, 0x4C, 0x08, 0x02, 0x03, 21, 0xF7},
                base_long);
        } else {
            router.process_short(static_cast<uint8_t>(0xB0 | channel), 0, 81,
                                 base_short);
            router.process_short(static_cast<uint8_t>(0xB0 | channel), 32, 112,
                                 base_short);
            router.process_short(static_cast<uint8_t>(0xC0 | channel), 21, 0,
                                 base_short);
        }
        router.process_long(
            {0xF0, 0x43, 0x10, 0x4C, 0x70, 0x00, 0x00, channel, 0xF7},
            base_long);
        router.process_short(static_cast<uint8_t>(0x90 | channel), 69, 100,
                             base_short);
        sxg::PluginBus bus;
        router.render_bus(bus, 512);
        return bus;
    };
    const sxg::PluginBus cc_bus = render_via(false);
    const sxg::PluginBus sysex_bus = render_via(true);
    REQUIRE(cc_bus.frames == sysex_bus.frames);
    REQUIRE(cc_bus.frames > 0);
    int64_t energy = 0;
    for (int i = 0; i < sysex_bus.frames * 2; ++i) {
        energy += std::abs(sysex_bus.plane[0][static_cast<size_t>(i)]);
    }
    CHECK(energy != 0);
    for (int plane = 0; plane < sxg::kPluginBusPlaneCount; ++plane) {
        for (int i = 0; i < cc_bus.frames * 2; ++i) {
            CHECK(cc_bus.plane[static_cast<size_t>(plane)]
                         [static_cast<size_t>(i)] ==
                  sysex_bus.plane[static_cast<size_t>(plane)]
                                [static_cast<size_t>(i)]);
        }
    }
}

TEST_CASE("PluginRouter selects a part-0 VL program from init via XG SysEx",
          "[plugin_router]") {
    auto render_via = [](bool sysex_program) {
        sxg::PluginRouter::Options options;
        options.pvl_enabled = true;
        options.pvl_polyphony = 8;
        options.rate_hz = 44100;
        sxg::PluginRouter router(options);
        router.initialize();
        REQUIRE(router.pvl_active());
        int base_vl_notes = 0;
        auto base_short = [&](uint8_t status, uint8_t, uint8_t) {
            if ((status & 0xF0u) == 0x90u) {
                ++base_vl_notes;
            }
        };
        auto base_long = [](const std::vector<uint8_t>&) {};
        // A base-XG note on part 0 before the SysEx setup must not become a
        // VL note; the later notes use the SysEx-selected VL program.
        router.process_short(0x90, 61, 127, base_short);
        router.process_short(0x80, 61, 0, base_short);
        if (sysex_program) {
            router.process_long(
                {0xF0, 0x43, 0x10, 0x4C, 0x08, 0x00, 0x07, 0x00, 0xF7},
                base_long);
            router.process_long(
                {0xF0, 0x43, 0x10, 0x4C, 0x08, 0x00, 0x01, 81, 0xF7},
                base_long);
            router.process_long(
                {0xF0, 0x43, 0x10, 0x4C, 0x08, 0x00, 0x02, 112, 0xF7},
                base_long);
            router.process_long(
                {0xF0, 0x43, 0x10, 0x4C, 0x08, 0x00, 0x03, 26, 0xF7},
                base_long);
        } else {
            router.process_short(0xB0, 0, 81, base_short);
            router.process_short(0xB0, 32, 112, base_short);
            router.process_short(0xC0, 26, 0, base_short);
        }
        router.process_long(
            {0xF0, 0x43, 0x10, 0x4C, 0x70, 0x00, 0x00, 0x00, 0xF7},
            base_long);
        router.process_short(0x90, 66, 127, base_short);
        sxg::PluginBus bus;
        router.render_bus(bus, 512);
        return std::make_pair(bus, base_vl_notes);
    };
    const auto cc = render_via(false);
    const auto sysex = render_via(true);
    // Only the initial base note reaches the base engine; the note after the
    // VL setup is suppressed from the base engine.
    CHECK(cc.second == 1);
    CHECK(sysex.second == 1);
    REQUIRE(sysex.first.frames == cc.first.frames);
    int64_t energy = 0;
    for (int i = 0; i < sysex.first.frames * 2; ++i) {
        energy += std::abs(
            sysex.first.plane[0][static_cast<size_t>(i)]);
    }
    CHECK(energy != 0);
    for (int plane = 0; plane < sxg::kPluginBusPlaneCount; ++plane) {
        for (int i = 0; i < cc.first.frames * 2; ++i) {
            CHECK(cc.first.plane[static_cast<size_t>(plane)]
                          [static_cast<size_t>(i)] ==
                  sysex.first.plane[static_cast<size_t>(plane)]
                                 [static_cast<size_t>(i)]);
        }
    }
}

TEST_CASE("PluginRouter alternate plugin synth reset rebuilds VL engines",
          "[plugin_router]") {
    sxg::PluginRouter::Options options;
    options.pvl_enabled = true;
    options.pvl_polyphony = 8;
    options.rate_hz = 44100;
    options.alternate_plugin_synth_reset = true;
    sxg::PluginRouter router(options);
    router.initialize();
    REQUIRE(router.pvl_active());

    int base_note_ons = 0;
    auto base_short = [&](uint8_t status, uint8_t, uint8_t) {
        if ((status & 0xF0u) == 0x90u) ++base_note_ons;
    };
    auto base_long = [](const std::vector<uint8_t>&) {};
    const uint8_t channel = 2;
    auto select_and_note = [&]() {
        router.process_short(static_cast<uint8_t>(0xB0 | channel), 0, 81,
                             base_short);
        router.process_short(static_cast<uint8_t>(0xB0 | channel), 32, 112,
                             base_short);
        router.process_short(static_cast<uint8_t>(0xC0 | channel), 21, 0,
                             base_short);
        router.process_long({0xF0, 0x43, 0x10, 0x4C, 0x70, 0x00, 0x00,
                             channel, 0xF7}, base_long);
        router.process_short(static_cast<uint8_t>(0x90 | channel), 69, 100,
                             base_short);
    };
    select_and_note();
    sxg::PluginBus bus;
    router.render_bus(bus, 512);
    int64_t first_energy = 0;
    for (int i = 0; i < 512 * 2; ++i) {
        first_energy += std::abs(bus.plane[0][static_cast<size_t>(i)]);
    }
    CHECK(first_energy > 0);

    // All Parameter Reset disposes the PVL engine in alternate mode. The
    // following setup must recreate it and still route the VL note away
    // from the base engine.
    const int before_reset_note_ons = base_note_ons;
    router.process_long({0xF0, 0x43, 0x10, 0x4C, 0x00, 0x00, 0x7F, 0x00, 0xF7},
                        base_long);
    select_and_note();
    CHECK(base_note_ons == before_reset_note_ons);
    router.render_bus(bus, 512);
    int64_t second_energy = 0;
    for (int i = 0; i < 512 * 2; ++i) {
        second_energy += std::abs(bus.plane[0][static_cast<size_t>(i)]);
    }
    CHECK(second_energy > 0);
}

TEST_CASE("PluginRouter honors SysEx resets and receive-switch enables",
          "[plugin_router]") {
    sxg::PluginRouter::Options options;
    options.pvl_enabled = true;
    options.pvl_polyphony = 8;
    options.rate_hz = 44100;
    sxg::PluginRouter router(options);
    router.initialize();
    REQUIRE(router.pvl_active());

    int base_note_ons = 0;
    auto base_short = [&](uint8_t status, uint8_t, uint8_t) {
        if ((status & 0xF0u) == 0x90u) {
            ++base_note_ons;
        }
    };
    auto base_long = [](const std::vector<uint8_t>&) {};
    const uint8_t channel = 2;
    auto select_vl_cc = [&]() {
        router.process_short(static_cast<uint8_t>(0xB0 | channel), 0, 81,
                             base_short);
        router.process_short(static_cast<uint8_t>(0xB0 | channel), 32, 112,
                             base_short);
        router.process_short(static_cast<uint8_t>(0xC0 | channel), 21, 0,
                             base_short);
    };
    auto select_vl_sysex = [&]() {
        router.process_long(
            {0xF0, 0x43, 0x10, 0x4C, 0x08, 0x02, 0x01, 81, 0xF7}, base_long);
        router.process_long(
            {0xF0, 0x43, 0x10, 0x4C, 0x08, 0x02, 0x02, 112, 0xF7}, base_long);
        router.process_long(
            {0xF0, 0x43, 0x10, 0x4C, 0x08, 0x02, 0x03, 21, 0xF7}, base_long);
    };
    auto assign_voice = [&]() {
        router.process_long(
            {0xF0, 0x43, 0x10, 0x4C, 0x70, 0x00, 0x00, channel, 0xF7},
            base_long);
    };
    auto press_note = [&]() {
        const int before = base_note_ons;
        router.process_short(static_cast<uint8_t>(0x90 | channel), 69, 100,
                             base_short);
        return base_note_ons - before;
    };

    // All Parameter Reset (00 00 7F) drops the VL bank selection/assignment.
    select_vl_sysex();
    assign_voice();
    CHECK(press_note() == 0);
    router.process_long({0xF0, 0x43, 0x10, 0x4C, 0x00, 0x00, 0x7F, 0x00, 0xF7},
                        base_long);
    CHECK(press_note() == 1);

    // GM On disables Bank Select CC routing until re-enabled via SysEx.
    select_vl_cc();
    assign_voice();
    CHECK(press_note() == 0);
    router.process_long({0xF0, 0x7E, 0x7F, 0x09, 0x01, 0xF7}, base_long);
    select_vl_cc();
    assign_voice();
    CHECK(press_note() == 1);
    router.process_long(
        {0xF0, 0x43, 0x10, 0x4C, 0x08, 0x02, 0x40, 0x01, 0xF7}, base_long);
    select_vl_cc();
    assign_voice();
    CHECK(press_note() == 0);

    // Receive Bank Select off blocks CC0/32 routing, but XG SysEx part
    // bank/program selection is not gated by that switch.
    router.process_long({0xF0, 0x7E, 0x7F, 0x09, 0x01, 0xF7}, base_long);
    router.process_long(
        {0xF0, 0x43, 0x10, 0x4C, 0x08, 0x02, 0x40, 0x00, 0xF7}, base_long);
    select_vl_cc();
    assign_voice();
    CHECK(press_note() == 1);
    select_vl_sysex();
    assign_voice();
    CHECK(press_note() == 0);
}
