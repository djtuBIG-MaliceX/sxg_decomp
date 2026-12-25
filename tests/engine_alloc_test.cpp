#include <catch2/catch_test_macros.hpp>

#include "sxg_embedded_tables.hpp"
#include "sxg_engine.hpp"
#include "sxg_tables.hpp"
#include "sxg_voice_param.hpp"

#include <array>
#include <cstdint>
#include <numeric>
#include <vector>

namespace {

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

TEST_CASE("Native polyphony clamps 32..512 and reserves evenly per channel") {
    ConfiguredEngine fixture;
    auto& engine = fixture.engine;

    engine.set_polyphony(1);
    CHECK(engine.polyphony() == 32);
    for (int ch = 0; ch < 16; ++ch) {
        CHECK(engine.part(ch).element_reserve == 2);
    }

    engine.set_polyphony(48);
    CHECK(engine.polyphony() == 48);
    int sum = 0;
    for (int ch = 0; ch < 16; ++ch) {
        CHECK(engine.part(ch).element_reserve == 3);
        sum += engine.part(ch).element_reserve;
    }
    CHECK(sum == 48);

    engine.set_polyphony(64);
    for (int ch = 0; ch < 16; ++ch) {
        CHECK(engine.part(ch).element_reserve == 4);
    }

    engine.set_polyphony(33);
    CHECK(engine.polyphony() == 33);
    sum = 0;
    for (int ch = 0; ch < 16; ++ch) {
        const int expect = ch == 0 ? 3 : 2;
        CHECK(engine.part(ch).element_reserve == expect);
        CHECK(engine.part(ch).element_reserve >= 2);
        sum += engine.part(ch).element_reserve;
    }
    CHECK(sum == 33);

    engine.set_polyphony(600);
    CHECK(engine.polyphony() == 512);
    for (int ch = 0; ch < 16; ++ch) {
        CHECK(engine.part(ch).element_reserve == 32);
    }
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

TEST_CASE("Released or one-shot-off voices are stolen before reserved active voices") {
    sxg::ParamTables tables = sxg::parse_param_tables(
        sxg::embedded::param_tables, sxg::embedded::param_tables_size);
    sxg::VoiceParamEngine voice_engine;
    voice_engine.tables = &tables;
    std::vector<sxg::VoiceParamState> states(512);
    for (int i = 0; i < 512; ++i) {
        voice_engine.voices[static_cast<size_t>(i)] = &states[static_cast<size_t>(i)];
        sxg::reset_voice(voice_engine, voice_engine.voices[static_cast<size_t>(i)]);
    }

    std::array<int8_t, 512> channels{};
    channels.fill(0);
    std::array<int, 16> counts{};
    std::array<int, 16> reserves{};
    reserves.fill(2);
    std::array<uint8_t, 512> low_priority{};
    low_priority.fill(0);

    // Part 0 is at its reserve floor with two active voices. Part 1 is over
    // its reserve with three active voices. A keyed-off one-shot in part 0
    // must still be consumable before the over-reserve active voices.
    channels[0] = channels[1] = 0;
    channels[2] = channels[3] = channels[4] = 1;
    counts[0] = 2;
    counts[1] = 3;
    for (int i = 0; i < 5; ++i) {
        voice_engine.active_mask[static_cast<size_t>(i >> 5)] |=
            1u << (i & 31);
        voice_engine.group_data[static_cast<size_t>(2 * i)] = 100 - i;
    }
    low_priority[1] = 1;
    CHECK(sxg::select_steal_candidate_reserved(
              voice_engine, 32, channels, counts, reserves, &low_priority) == 1);

    // Without a low-priority slot, reservation protection picks the
    // over-reserve part rather than dipping into part 0's reserved voices.
    low_priority.fill(0);
    CHECK(sxg::select_steal_candidate_reserved(
              voice_engine, 32, channels, counts, reserves, &low_priority) == 4);

    // A released tail (channel/note association cleared) is detected by the
    // caller as low priority and has the same consumable behavior.
    low_priority[0] = 1;
    CHECK(sxg::select_steal_candidate_reserved(
              voice_engine, 32, channels, counts, reserves, &low_priority) == 0);
}
