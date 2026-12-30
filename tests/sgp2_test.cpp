#include "sxg_sgp2.hpp"
#include "sxg_sgp2_engine.hpp"
#include "sxg_plugin_bus.hpp"
#include "sxg_wave_bank.hpp"
#include "sxg_sgp2_effect_tables.hpp"
#include "sxg_sgp2_setup_tables.hpp"

#include <catch2/catch_test_macros.hpp>

#include <algorithm>
#include <cmath>
#include <cstring>
#include <vector>

namespace {

void put_le16(std::vector<uint8_t>& data, size_t off, uint16_t v) {
    data[off] = static_cast<uint8_t>(v & 0xFF);
    data[off + 1] = static_cast<uint8_t>(v >> 8);
}

void put_le32(std::vector<uint8_t>& data, size_t off, uint32_t v) {
    data[off] = static_cast<uint8_t>(v & 0xFF);
    data[off + 1] = static_cast<uint8_t>((v >> 8) & 0xFF);
    data[off + 2] = static_cast<uint8_t>((v >> 16) & 0xFF);
    data[off + 3] = static_cast<uint8_t>((v >> 24) & 0xFF);
}

std::vector<uint8_t> make_metadata(bool with_drum_voice = false) {
    const uint32_t sec0 = 0x40;
    const uint32_t sec1 = sec0 + 0x4000;
    const uint32_t sec2 = sec1 + 0x5700;
    const uint32_t table2 = sec2;
    const uint32_t voice_count = with_drum_voice ? 2u : 1u;
    const uint32_t voice0_off = table2 + voice_count * 4;
    const uint32_t voice1_off = voice0_off + 44;
    // Each voice: 16-byte header + 12-byte group + 16-byte zone = 44 bytes.
    const uint32_t sec3 = voice0_off + voice_count * 44;
    const uint32_t table3 = sec3;
    const uint32_t param_off = table3 + 4;
    const uint32_t sec4 = param_off + 20;
    const uint32_t sec5 = sec4 + 4 * 128;
    const uint32_t sec6 = sec5 + 128;
    const uint32_t sec8 = sec6 + 20;
    const uint32_t total = sec8 + 24 * 2;
    std::vector<uint8_t> data(total, 0);
    std::memcpy(data.data(), "UTG VPRM 06 07 28 15 28", 23);
    const uint32_t offsets[10] = {
        sec0, sec1, sec2, sec3, sec4, sec5, sec6, 0xFFFFFFFFu, sec8, 0xFFFFFFFFu};
    for (size_t i = 0; i < 10; ++i) put_le32(data, 0x18 + i * 4, offsets[i]);

    // Empty mappings use 0xFF; configure bank 0/0 -> row 0 and program 0.
    std::fill(data.begin() + sec0, data.begin() + sec0 + 0x4000, 0xFF);
    for (size_t i = 0; i < 87u * 128u; ++i) {
        put_le16(data, sec1 + i * 2, 0xFFFF);
    }
    data[sec0 + 0] = 0;
    put_le16(data, sec1 + 0, 0);
    if (with_drum_voice) {
        // Bank 0/0 program 26 is melodic voice 0; bank 127/0 program 0 and 26
        // resolve to the percussion voice 1 (row 1 has program 0 only).
        put_le16(data, sec1 + 26 * 2, 0);
        data[sec0 + 127u * 128u] = 1;
        put_le16(data, sec1 + 128u * 2, 1);
    }

    put_le32(data, table2, voice0_off);
    if (with_drum_voice) {
        put_le32(data, table2 + 4, voice1_off);
    }
    auto write_voice = [&](uint32_t voice_off, bool drum) {
        // Voice header: field1 (+1) marks a percussion/drum voice.
        data[voice_off + 0] = 0;
        data[voice_off + 1] = drum ? 1 : 0;
        data[voice_off + 2] = 1;  // one group
        // Group: one entry, transpose 0, center 60, mode 0.
        data[voice_off + 16] = 0;
        data[voice_off + 16 + 1] = 1;
        data[voice_off + 16 + 2] = 0;
        data[voice_off + 16 + 3] = 60;
        data[voice_off + 16 + 4] = 0;
        // Zone: key 0..127, vel 1..127, layer mask 0, param 0.
        const uint32_t zone = voice_off + 16 + 12;
        data[zone + 0] = 127;
        data[zone + 1] = 0;
        data[zone + 2] = 127;
        data[zone + 3] = 1;
        data[zone + 6] = 0;
        put_le32(data, zone + 8, 0xFFFFFFFFu);
        put_le32(data, zone + 12, 0);
    };
    write_voice(voice0_off, false);
    if (with_drum_voice) {
        write_voice(voice1_off, true);
    }

    // Parameter record: sample 0 at +6, chain selector positive at +12.
    put_le32(data, table3, param_off);
    put_le16(data, param_off + 4, 0xFFFF);
    put_le16(data, param_off + 6, 0);
    put_le16(data, param_off + 8, 0xFFFF);
    data[param_off + 12] = 0;

    // Sample 0: anchor=8 bytes, attack=2 frames (4 bytes), loop=4 frames.
    const uint32_t sample = sec6;
    data[sample + 0] = 60;  // root key
    data[sample + 3] = 0;
    data[sample + 5] = 3;
    data[sample + 6] = 0x80;  // one-shot
    put_le32(data, sample + 8, 2);
    put_le32(data, sample + 12, 2);
    put_le32(data, sample + 16, 4);
    return data;
}

std::vector<uint8_t> make_looping_metadata() {
    auto bytes = make_metadata();
    auto le32_at = [&](size_t off) {
        return static_cast<uint32_t>(bytes[off]) |
               (static_cast<uint32_t>(bytes[off + 1]) << 8) |
               (static_cast<uint32_t>(bytes[off + 2]) << 16) |
               (static_cast<uint32_t>(bytes[off + 3]) << 24);
    };
    const size_t sample_off = le32_at(0x18 + 6 * 4);
    bytes[sample_off + 6] = 0x00;  // stored loop
    put_le32(bytes, sample_off + 16, 32);
    // The synthetic metadata's zeroed sub block enables the amplitude EG;
    // select a fast release rate index so release/pedal tests can observe
    // voice retirement quickly (matching other SGP2 release probes).
    const size_t param_off = le32_at(le32_at(0x18 + 3 * 4));
    const size_t sub_off = param_off + 56;
    if (sub_off + 6 <= bytes.size()) {
        bytes[sub_off + 5] = 120;
    }
    return bytes;
}

std::vector<uint8_t> make_filter_metadata() {
    auto bytes = make_looping_metadata();
    auto le32_at = [&](size_t off) {
        return static_cast<uint32_t>(bytes[off]) |
               (static_cast<uint32_t>(bytes[off + 1]) << 8) |
               (static_cast<uint32_t>(bytes[off + 2]) << 16) |
               (static_cast<uint32_t>(bytes[off + 3]) << 24);
    };
    const size_t param_off = le32_at(le32_at(0x18 + 3 * 4));
    // With zero base/sub block flags, param_deep_block resolves to
    // param_off + 92 inside the existing section-4 slack.
    const size_t deep = param_off + 92;
    const size_t fd = deep + 44;
    bytes[fd + 0] = 0xC0;       // active low-pass filter stage
    bytes[fd + 1] = 64;         // base resonance
    bytes[fd + 2] = 0x00;       // base cutoff = 0x4000
    bytes[fd + 3] = 0x40;
    bytes[fd + 10] = 0xFF;      // no key curve
    bytes[fd + 11] = 0xFF;
    bytes[fd + 12] = 0x00;      // velocity curve 0
    bytes[fd + 13] = 0x00;
    bytes[fd + 16] = 0xFF;      // no resonance velocity curve
    bytes[fd + 17] = 0xFF;
    bytes[fd + 18] = 0x0F;      // nonzero velocity curve multiplier
    const size_t sec5 = le32_at(0x18 + 5 * 4);
    for (size_t i = 0; i < 128; ++i) {
        bytes[sec5 + i] = static_cast<uint8_t>(i * 2);
    }
    return bytes;
}

std::vector<uint8_t> make_loop_wave() {
    std::vector<uint8_t> wave(128, 0);
    for (size_t f = 2; f < 36; ++f) {
        const int16_t value = static_cast<int16_t>(12000);
        wave[f * 2] = static_cast<uint8_t>(value & 0xFF);
        wave[f * 2 + 1] = static_cast<uint8_t>((value >> 8) & 0xFF);
    }
    return wave;
}

// Metadata with several program rows and one note-only voice per row so a
// note_on probe identifies exactly which resolved voice is active.
std::vector<uint8_t> make_fallback_metadata() {
    const uint32_t sec0 = 0x40;
    const uint32_t sec1 = sec0 + 0x4000;
    const uint32_t sec2 = sec1 + 0x5700;
    const uint32_t table2 = sec2;
    constexpr uint32_t voice_count = 14;
    const uint32_t voice0_off = table2 + voice_count * 4;
    const uint32_t sec3 = voice0_off + voice_count * 44;
    const uint32_t table3 = sec3;
    const uint32_t param_off = table3 + 4;
    const uint32_t sec4 = param_off + 20;
    const uint32_t sec5 = sec4 + 4 * 128;
    const uint32_t sec6 = sec5 + 128;
    const uint32_t sec8 = sec6 + 20;
    const uint32_t total = sec8 + 24 * 2;
    std::vector<uint8_t> data(total, 0);
    std::memcpy(data.data(), "UTG VPRM 06 07 28 15 28", 23);
    const uint32_t offsets[10] = {
        sec0, sec1, sec2, sec3, sec4, sec5, sec6, 0xFFFFFFFFu, sec8, 0xFFFFFFFFu};
    for (size_t i = 0; i < 10; ++i) put_le32(data, 0x18 + i * 4, offsets[i]);
    std::fill(data.begin() + sec0, data.begin() + sec0 + 0x4000, 0xFF);
    for (size_t i = 0; i < 87u * 128u; ++i) {
        put_le16(data, sec1 + i * 2, 0xFFFF);
    }
    // Rows 0..7: bank 0/0 and 0/1, GM2 121/0 and 121/1, drum banks
    // 127/0 and 120/0, SFX bank 64/0, and bank 126/0.
    data[sec0 + 0 * 128 + 0] = 0;
    data[sec0 + 0 * 128 + 1] = 1;
    data[sec0 + 121 * 128 + 0] = 2;
    data[sec0 + 121 * 128 + 1] = 3;
    data[sec0 + 127 * 128 + 0] = 4;
    data[sec0 + 120 * 128 + 0] = 5;
    data[sec0 + 64 * 128 + 0] = 6;
    data[sec0 + 126 * 128 + 0] = 7;
    auto set_program = [&](uint32_t row, uint32_t program, uint32_t voice) {
        put_le16(data, sec1 + (row * 128u + program) * 2u,
                 static_cast<uint16_t>(voice));
    };
    set_program(0, 0, 0);
    set_program(0, 5, 1);
    set_program(0, 6, 2);
    set_program(0, 8, 3);
    set_program(1, 5, 4);
    set_program(1, 6, 5);
    set_program(2, 5, 6);
    set_program(3, 5, 7);
    set_program(4, 0, 8);
    set_program(4, 25, 9);
    set_program(5, 0, 10);
    set_program(5, 25, 11);
    set_program(6, 0, 12);
    set_program(7, 0, 13);

    for (uint32_t i = 0; i < voice_count; ++i) {
        put_le32(data, table2 + i * 4, voice0_off + i * 44);
    }
    for (uint32_t i = 0; i < voice_count; ++i) {
        const uint32_t voice_off = voice0_off + i * 44;
        data[voice_off + 1] = (i >= 8 && i != 12) ? 1 : 0;
        data[voice_off + 2] = 1;
        data[voice_off + 16 + 1] = 1;
        data[voice_off + 16 + 3] = 60;
        const uint32_t zone = voice_off + 16 + 12;
        const uint8_t key = static_cast<uint8_t>(50 + i);
        data[zone + 0] = key;
        data[zone + 1] = key;
        data[zone + 2] = 127;
        data[zone + 3] = 1;
        put_le32(data, zone + 8, 0xFFFFFFFFu);
        put_le32(data, zone + 12, 0);
    }

    put_le32(data, table3, param_off);
    put_le16(data, param_off + 4, 0xFFFF);
    put_le16(data, param_off + 6, 0);
    put_le16(data, param_off + 8, 0xFFFF);
    data[param_off + 12] = 0;

    const uint32_t sample = sec6;
    data[sample + 0] = 60;
    data[sample + 5] = 3;
    data[sample + 6] = 0x80;
    put_le32(data, sample + 8, 2);
    put_le32(data, sample + 12, 2);
    put_le32(data, sample + 16, 4);
    return data;
}

}  // namespace

TEST_CASE("SGP2 metadata parses voices, zones, samples and drum setup") {
    const auto bytes = make_metadata();
    REQUIRE(sxg::sgp2::is_metadata(bytes));
    const auto meta = sxg::sgp2::Metadata::parse(bytes);
    REQUIRE(meta.voices.size() == 1);
    REQUIRE(meta.params.size() == 1);
    REQUIRE(meta.samples.size() == 1);
    REQUIRE(meta.drum_setup.size() == 2);
    REQUIRE(meta.voices[0].groups.size() == 1);
    REQUIRE(meta.voices[0].groups[0].entries.size() == 1);

    uint16_t voice = 0;
    REQUIRE(meta.lookup_voice(0, 0, 0, &voice));
    REQUIRE(voice == 0);
    REQUIRE_FALSE(meta.lookup_voice(1, 0, 0, &voice));

    const auto matches = meta.find_entries(0, 60, 100, 0);
    REQUIRE(matches.size() == 1);
    REQUIRE(matches[0].key == 60);

    const auto& rec = meta.samples[0];
    REQUIRE(rec.anchor_byte() == 8);
    REQUIRE(rec.start_byte() == 4);
    REQUIRE(rec.end_byte() == 16);
    REQUIRE(rec.frame_count() == 6);
    REQUIRE(rec.sample_mode() == 3);
    REQUIRE(meta.param_record_offset(0) == meta.params[0].offset);

    std::vector<uint8_t> wave(32);
    for (size_t i = 0; i < wave.size(); ++i) wave[i] = static_cast<uint8_t>(i);
    const auto pcm = sxg::sgp2::sample_pcm_bytes(rec, wave);
    REQUIRE(pcm.size() == 12);
    REQUIRE(pcm[0] == 4);
    REQUIRE(pcm.back() == 15);
}

TEST_CASE("SGP2 wave ROM encryption and decryption round-trip") {
    std::vector<uint8_t> plain(512);
    for (size_t i = 0; i < plain.size(); ++i) {
        plain[i] = static_cast<uint8_t>((i * 37u + 11u) & 0xFFu);
    }
    const auto encrypted = sxg::sgp2::encrypt_wave_plain(plain);
    REQUIRE(sxg::sgp2::decrypt_wave_plain(encrypted) == plain);
    auto runtime = sxg::sgp2::decrypt_wave_runtime(encrypted);
    for (uint8_t& b : runtime) b ^= 0x5A;
    REQUIRE(runtime == plain);
}

TEST_CASE("SGP2 rejects non-UTG metadata") {
    std::vector<uint8_t> data(0x40, 0);
    REQUIRE_FALSE(sxg::sgp2::is_metadata(data));
    REQUIRE_THROWS_AS(sxg::sgp2::Metadata::parse(data), std::runtime_error);
}

TEST_CASE("SGP2 native engine renders selected sample and stops at end") {
    const auto meta = sxg::sgp2::Metadata::parse(make_metadata());
    std::vector<uint8_t> wave(64, 0);
    // Sample 0 spans frames 2..7; put a simple alternating signal there.
    for (size_t f = 2; f < 8; ++f) {
        const int16_t value = static_cast<int16_t>(4000 + 600 * f);
        wave[f * 2] = static_cast<uint8_t>(value & 0xFF);
        wave[f * 2 + 1] = static_cast<uint8_t>((value >> 8) & 0xFF);
    }
    REQUIRE(sxg::sgp2::decode_wave_auto(meta, wave) == wave);
    REQUIRE(sxg::sgp2::decode_wave_auto(
                meta, sxg::sgp2::encrypt_wave_plain(wave)) == wave);

    sxg::Sgp2Engine engine;
    engine.configure(meta, wave, 44100, 32);
    engine.set_polyphony(4);
    REQUIRE(engine.ready());
    REQUIRE(engine.polyphony() == 4);
    engine.control_change(0, 91, 0);  // dry: disable reverb send
    REQUIRE(engine.note_on(0, 60, 100));
    std::vector<int16_t> pcm(128 * 2, 0);
    REQUIRE(engine.render_block(128, pcm.data()));
    bool nonzero = false;
    for (int16_t v : pcm) {
        if (v != 0) {
            nonzero = true;
            break;
        }
    }
    REQUIRE(nonzero);
    // One-shot sample is only six frames long; later frames must be silent.
    for (size_t i = 64 * 2; i < pcm.size(); ++i) {
        REQUIRE(pcm[i] == 0);
    }
}

TEST_CASE("SGP2 folds plugin variation plane into dry output") {
    const auto meta = sxg::sgp2::Metadata::parse(make_metadata());
    std::vector<uint8_t> wave(64, 0);
    sxg::Sgp2Engine engine;
    engine.configure(meta, wave, 44100, 32);
    sxg::PluginBus bus;
    bus.frames = 64;
    for (int i = 0; i < 64 * 2; ++i) {
        bus.plane[3][static_cast<size_t>(i)] = 16384;
    }
    std::vector<int16_t> pcm(64 * 2, 0);
    REQUIRE(engine.render_block(64, pcm.data(), 4, &bus));
    int peak = 0;
    for (int16_t v : pcm) {
        peak = std::max(peak, std::abs(static_cast<int>(v)));
    }
    CHECK(peak > 8000);
}

TEST_CASE("SGP2 drum voices are selected by patch, not channel") {
    const auto meta = sxg::sgp2::Metadata::parse(make_metadata(true));
    std::vector<uint8_t> wave(128, 0);
    for (size_t f = 2; f < 8; ++f) {
        const int16_t value = static_cast<int16_t>(10000 + 1000 * f);
        wave[f * 2] = static_cast<uint8_t>(value & 0xFF);
        wave[f * 2 + 1] = static_cast<uint8_t>((value >> 8) & 0xFF);
    }

    sxg::Sgp2Engine drum;
    drum.configure(meta, wave, 44100, 32);
    drum.control_change(15, 91, 0);
    drum.control_change(15, 93, 0);
    drum.control_change(15, 0, 127);   // Bank MSB 127
    drum.control_change(15, 32, 0);    // Bank LSB 0
    drum.program_change(15, 26);       // invalid kit PC -> fallback kit 0
    REQUIRE(drum.note_on(15, 36, 100));
    std::vector<int16_t> drum_pcm(128 * 2, 0);
    drum.render_block(128, drum_pcm.data());

    // Channel 0 bank 0/0 PC26 is melodic voice 0; at key 60 its root key
    // matches, so its playback ratio is 1.0 like a drum voice at any key.
    sxg::Sgp2Engine reference;
    reference.configure(meta, wave, 44100, 32);
    reference.control_change(0, 91, 0);
    reference.control_change(0, 93, 0);
    reference.program_change(0, 26);
    REQUIRE(reference.note_on(0, 60, 100));
    std::vector<int16_t> reference_pcm(128 * 2, 0);
    reference.render_block(128, reference_pcm.data());

    size_t drum_nonzero = 0;
    size_t reference_nonzero = 0;
    for (size_t i = 0; i < drum_pcm.size(); i += 2) {
        if (drum_pcm[i] != 0) ++drum_nonzero;
        if (reference_pcm[i] != 0) ++reference_nonzero;
    }
    REQUIRE(drum_nonzero > 0);
    REQUIRE(drum_nonzero == reference_nonzero);
    REQUIRE(drum_pcm == reference_pcm);

    // The same bank-127 kit on channel 10 and channel 15 is identical.
    sxg::Sgp2Engine channel10;
    channel10.configure(meta, wave, 44100, 32);
    channel10.control_change(9, 91, 0);
    channel10.control_change(9, 93, 0);
    channel10.control_change(9, 0, 127);
    channel10.control_change(9, 32, 0);
    channel10.program_change(9, 26);
    REQUIRE(channel10.note_on(9, 36, 100));
    std::vector<int16_t> channel10_pcm(128 * 2, 0);
    channel10.render_block(128, channel10_pcm.data());
    REQUIRE(channel10_pcm == drum_pcm);
}

TEST_CASE("SGP2 native engine handles sustain pedal and pitch bend") {
    const auto meta = sxg::sgp2::Metadata::parse(make_metadata());
    std::vector<uint8_t> wave(128, 0);
    for (size_t f = 2; f < 8; ++f) {
        const int16_t value = 16000;
        wave[f * 2] = static_cast<uint8_t>(value & 0xFF);
        wave[f * 2 + 1] = static_cast<uint8_t>((value >> 8) & 0xFF);
    }
    sxg::Sgp2Engine engine;
    engine.configure(meta, wave, 44100, 32);
    engine.control_change(0, 64, 127);
    REQUIRE(engine.note_on(0, 60, 100));
    engine.note_off(0, 60);
    std::vector<int16_t> pcm(64 * 2, 0);
    engine.render_block(64, pcm.data());
    bool nonzero = false;
    for (int16_t v : pcm) {
        if (v != 0) nonzero = true;
    }
    REQUIRE(nonzero);
    engine.pitch_bend(0, 0, 0x7F);
    engine.control_change(0, 64, 0);
    engine.all_sound_off();
    std::fill(pcm.begin(), pcm.end(), 1);
    engine.render_block(64, pcm.data());
    REQUIRE(std::all_of(pcm.begin(), pcm.end(),
                        [](int16_t v) { return v == 0; }));
}

TEST_CASE("SGP2 Note Off releases only the oldest stacked same-key instance") {
    const auto meta = sxg::sgp2::Metadata::parse(make_looping_metadata());
    const auto wave = make_loop_wave();
    sxg::Sgp2Engine engine;
    engine.configure(meta, wave, 44100, 32);
    engine.set_reverb_enabled(false);
    engine.set_chorus_enabled(false);
    engine.control_change(0, 91, 0);
    engine.control_change(0, 93, 0);

    REQUIRE(engine.note_on(0, 60, 100));
    REQUIRE(engine.note_on(0, 60, 100));
    REQUIRE(engine.note_on(0, 60, 100));
    CHECK(engine.active_voice_count(0, 60) == 3);

    std::vector<int16_t> pcm(4096 * 2, 0);
    engine.note_off(0, 60);
    for (int block = 0; block < 8; ++block) {
        engine.render_block(512, pcm.data());
    }
    // Only the oldest instance was keyed off; the two newer stacked notes
    // must remain held and sounding.
    CHECK(engine.active_voice_count(0, 60) == 2);

    engine.note_off(0, 60);
    for (int block = 0; block < 8; ++block) {
        engine.render_block(512, pcm.data());
    }
    CHECK(engine.active_voice_count(0, 60) == 1);

    engine.note_off(0, 60);
    for (int block = 0; block < 8; ++block) {
        engine.render_block(512, pcm.data());
    }
    CHECK(engine.active_voice_count(0, 60) == 0);
}

TEST_CASE("SGP2 sostenuto captures held notes and releases on pedal-up") {
    const auto meta = sxg::sgp2::Metadata::parse(make_looping_metadata());
    const auto wave = make_loop_wave();
    sxg::Sgp2Engine engine;
    engine.configure(meta, wave, 44100, 32);
    std::vector<int16_t> pcm(4096 * 2, 0);

    REQUIRE(engine.note_on(0, 60, 100));
    engine.control_change(0, 66, 127);
    engine.note_off(0, 60);
    CHECK(engine.active_voice_count(0, 60) == 1);
    // A note started after sostenuto is down is not captured and releases
    // normally while the pedal remains held.
    REQUIRE(engine.note_on(0, 62, 100));
    engine.note_off(0, 62);
    engine.render_block(4096, pcm.data());
    CHECK(engine.active_voice_count(0, 62) == 0);
    CHECK(engine.active_voice_count(0, 60) == 1);
    // Pedal-up releases the captured voice.
    engine.control_change(0, 66, 0);
    engine.render_block(4096, pcm.data());
    CHECK(engine.active_voice_count(0, 60) == 0);

    // CC64 and CC66 are independent holds: releasing CC64 while a captured
    // note is still held by sostenuto must not release it.
    sxg::Sgp2Engine both;
    both.configure(meta, wave, 44100, 32);
    REQUIRE(both.note_on(0, 64, 100));
    both.control_change(0, 64, 127);
    both.control_change(0, 66, 127);
    both.note_off(0, 64);
    both.control_change(0, 64, 0);
    both.render_block(4096, pcm.data());
    CHECK(both.active_voice_count(0, 64) == 1);
    both.control_change(0, 66, 0);
    both.render_block(4096, pcm.data());
    CHECK(both.active_voice_count(0, 64) == 0);
}

TEST_CASE("SGP2 soft pedal shifts the filter velocity curve at note-on") {
    const auto meta = sxg::sgp2::Metadata::parse(make_filter_metadata());
    const auto wave = make_loop_wave();
    auto render = [&](bool soft) {
        sxg::Sgp2Engine engine;
        engine.configure(meta, wave, 44100, 32);
        if (soft) engine.control_change(0, 67, 127);
        REQUIRE(engine.note_on(0, 60, 100));
        std::vector<int16_t> pcm(512 * 2, 0);
        engine.render_block(512, pcm.data());
        return pcm;
    };
    const auto normal = render(false);
    const auto soft = render(true);
    REQUIRE(normal != soft);
}

TEST_CASE("SGP2 caps element pool at reference 32 slots for high polyphony settings") {
    const auto meta = sxg::sgp2::Metadata::parse(make_looping_metadata());
    const auto wave = make_loop_wave();
    sxg::Sgp2Engine reference;
    sxg::Sgp2Engine requested;
    reference.configure(meta, wave, 44100, 32);
    requested.configure(meta, wave, 44100, 512);
    REQUIRE(reference.polyphony() == 32);
    REQUIRE(requested.polyphony() == 32);
    requested.set_polyphony(128);
    REQUIRE(requested.polyphony() == 32);

    // SGP2.OLD keeps 32 element slots and 64 voice objects regardless of
    // host polyphony. Playing beyond 32 notes must allocate by stealing
    // instead of dropping notes.
    for (int i = 0; i < 40; ++i) {
        REQUIRE(reference.note_on(0, 40 + i, 100));
        REQUIRE(requested.note_on(0, 40 + i, 100));
    }
    CHECK(reference.active_voice_count() == 32);
    CHECK(requested.active_voice_count() == 32);

    std::vector<int16_t> reference_pcm(512 * 2, 0);
    std::vector<int16_t> requested_pcm(512 * 2, 0);
    reference.render_block(512, reference_pcm.data());
    requested.render_block(512, requested_pcm.data());
    CHECK(reference_pcm == requested_pcm);
}

TEST_CASE("SGP2 element pool steals by rank and highest slot on tie") {
    const auto meta = sxg::sgp2::Metadata::parse(make_looping_metadata());
    const auto wave = make_loop_wave();
    sxg::Sgp2Engine engine;
    engine.configure(meta, wave, 44100, 5);

    // GS Partial Reserve 40 01 10..1F is parsed, but SGP2.OLD's element
    // pool selector does not apply a per-part reserve floor to victim choice.
    // Fill all five elements: each note takes the next FIFO element. All
    // ranks remain at their initial value 1, so selector 0 steals the highest
    // element slot (element 4, channel 0 note 65).
    std::vector<uint8_t> gs{0xF0, 0x41, 0x10, 0x42, 0x12,
                            0x40, 0x01, 0x10};
    for (int i = 0; i < 16; ++i) gs.push_back(i == 1 ? 3 : 2);
    gs.push_back(0x17);  // checksum value is ignored by the parser
    gs.push_back(0xF7);
    engine.sysex(gs);

    REQUIRE(engine.note_on(1, 60, 100));
    REQUIRE(engine.note_on(0, 60, 100));
    REQUIRE(engine.note_on(0, 62, 100));
    REQUIRE(engine.note_on(0, 64, 100));
    REQUIRE(engine.note_on(0, 65, 100));
    REQUIRE(engine.note_on(1, 67, 100));
    CHECK(engine.active_voice_count(0, 60) == 1);
    CHECK(engine.active_voice_count(0, 62) == 1);
    CHECK(engine.active_voice_count(0, 64) == 1);
    CHECK(engine.active_voice_count(0, 65) == 0);
    CHECK(engine.active_voice_count(1, 60) == 1);
    CHECK(engine.active_voice_count(1, 67) == 1);
}

TEST_CASE("SGP2 Active Sensing timeout sends All Notes Off") {
    const auto meta = sxg::sgp2::Metadata::parse(make_looping_metadata());
    const auto wave = make_loop_wave();
    sxg::Sgp2Engine engine;
    engine.configure(meta, wave, 44100, 32);
    REQUIRE(engine.note_on(0, 60, 100));
    engine.active_sensing();
    std::vector<int16_t> pcm(13231 * 2, 0);
    engine.render_block(13230, pcm.data());
    CHECK(engine.active_voice_count(0, 60) == 1);
    engine.render_block(1, pcm.data());
    std::vector<int16_t> release_pcm(4096 * 2, 0);
    engine.render_block(1, release_pcm.data());
    engine.render_block(4096, release_pcm.data());
    CHECK(engine.active_voice_count(0, 60) == 0);
}

TEST_CASE("SGP2 All Notes Off before first render drops the pending voice") {
    const auto meta = sxg::sgp2::Metadata::parse(make_looping_metadata());
    const auto wave = make_loop_wave();
    sxg::Sgp2Engine engine;
    engine.configure(meta, wave, 44100, 32);
    engine.control_change(0, 91, 0);
    engine.control_change(0, 93, 0);
    REQUIRE(engine.note_on(0, 60, 100));
    engine.control_change(0, 123, 0);
    std::vector<int16_t> pcm(512 * 2, 0);
    engine.render_block(512, pcm.data());
    CHECK(engine.active_voice_count(0, 60) == 0);
    for (int16_t sample : pcm) {
        CHECK(sample == 0);
    }
}

TEST_CASE("SGP2 GS bend pitch control sets part bend range") {
    auto bytes = make_metadata();
    const uint32_t sec0 = 0x40;
    const uint32_t sec1 = sec0 + 0x4000;
    // GS reset maps melodic parts to bank 119; point row 119/0 program 0
    // at the same voice as bank 0/0 so the test exercises GS mode.
    bytes[sec0 + 119u * 128u] = 0;
    put_le16(bytes, sec1, 0);
    const auto meta = sxg::sgp2::Metadata::parse(bytes);
    std::vector<uint8_t> wave(128, 0);
    for (size_t f = 2; f < 8; ++f) {
        const int16_t value = static_cast<int16_t>(12000 + 700 * f);
        wave[f * 2] = static_cast<uint8_t>(value & 0xFF);
        wave[f * 2 + 1] = static_cast<uint8_t>((value >> 8) & 0xFF);
    }
    auto render = [&](bool use_gs) {
        sxg::Sgp2Engine engine;
        engine.configure(meta, wave, 44100, 32);
        engine.sysex({0xF0, 0x41, 0x10, 0x42, 0x12, 0x40, 0x00,
                      0x7F, 0x00, 0x41, 0xF7});
        if (use_gs) {
            // 40 24 10 4C: channel 3 (part 4) bend range = 76 - 64 = 12.
            engine.sysex({0xF0, 0x41, 0x10, 0x42, 0x12, 0x40, 0x24,
                          0x10, 0x4C, 0x00, 0xF7});
        } else {
            engine.control_change(3, 101, 0);
            engine.control_change(3, 100, 0);
            engine.control_change(3, 6, 12);
            engine.control_change(3, 38, 0);
        }
        engine.control_change(3, 91, 0);
        engine.control_change(3, 93, 0);
        engine.program_change(3, 0);
        REQUIRE(engine.note_on(3, 60, 100));
        engine.pitch_bend(3, 0x7F, 0x7F);
        std::vector<int16_t> pcm(32 * 2, 0);
        REQUIRE(engine.render_block(32, pcm.data()));
        return pcm;
    };
    const auto gs_pcm = render(true);
    const auto rpn_pcm = render(false);
    REQUIRE(gs_pcm == rpn_pcm);
}

TEST_CASE("SGP2 XG/GS pitch bend SysEx honor allow_extended_pitch_bend") {
    auto bytes = make_metadata();
    const uint32_t sec0 = 0x40;
    const uint32_t sec1 = sec0 + 0x4000;
    bytes[sec0 + 119u * 128u] = 0;
    put_le16(bytes, sec1, 0);
    const auto meta = sxg::sgp2::Metadata::parse(bytes);
    std::vector<uint8_t> wave(128, 0);
    for (size_t f = 2; f < 8; ++f) {
        const int16_t value = static_cast<int16_t>(12000 + 700 * f);
        wave[f * 2] = static_cast<uint8_t>(value & 0xFF);
        wave[f * 2 + 1] = static_cast<uint8_t>((value >> 8) & 0xFF);
    }
    // kind: 0 = RPN bend sensitivity, 1 = GS 40 24 10, 2 = XG 08 03 23.
    auto render = [&](int kind, bool extended, int value) {
        sxg::Sgp2Engine engine;
        engine.configure(meta, wave, 44100, 32);
        if (extended) {
            engine.set_allow_extended_pitch_bend(true);
        }
        engine.sysex({0xF0, 0x41, 0x10, 0x42, 0x12, 0x40, 0x00,
                      0x7F, 0x00, 0x41, 0xF7});
        if (kind == 1) {
            engine.sysex({0xF0, 0x41, 0x10, 0x42, 0x12, 0x40, 0x24,
                          0x10, static_cast<uint8_t>(value), 0x00, 0xF7});
        } else if (kind == 2) {
            engine.sysex({0xF0, 0x43, 0x10, 0x4C, 0x08, 0x03, 0x23,
                          static_cast<uint8_t>(value), 0x00, 0xF7});
        } else {
            engine.control_change(3, 101, 0);
            engine.control_change(3, 100, 0);
            engine.control_change(3, 6, value);
            engine.control_change(3, 38, 0);
        }
        engine.control_change(3, 91, 0);
        engine.control_change(3, 93, 0);
        engine.program_change(3, 0);
        REQUIRE(engine.note_on(3, 60, 100));
        engine.pitch_bend(3, 0x7F, 0x7F);
        std::vector<int16_t> pcm(32 * 2, 0);
        REQUIRE(engine.render_block(32, pcm.data()));
        return pcm;
    };
    // GS/XG value 76 = 12 semitones; within both limits.
    REQUIRE(render(1, false, 76) == render(0, false, 12));
    REQUIRE(render(2, false, 76) == render(0, false, 12));
    // Value 127 requests 63 semitones: default clamps to 24, extended allows 63.
    REQUIRE(render(1, false, 127) == render(0, false, 24));
    REQUIRE(render(2, false, 127) == render(0, false, 24));
    REQUIRE(render(1, true, 127) == render(0, true, 63));
    REQUIRE(render(2, true, 127) == render(0, true, 63));
}

TEST_CASE("SGP2 CC5/CC65 portamento glides from the previous note") {
    auto bytes = make_metadata();
    auto le32_at = [&](size_t off) {
        return static_cast<uint32_t>(bytes[off]) |
               (static_cast<uint32_t>(bytes[off + 1]) << 8) |
               (static_cast<uint32_t>(bytes[off + 2]) << 16) |
               (static_cast<uint32_t>(bytes[off + 3]) << 24);
    };
    const size_t sample_off = le32_at(0x18 + 6 * 4);
    bytes[sample_off + 6] = 0x00;  // loop the sample
    put_le32(bytes, sample_off + 16, 32);  // 32-frame loop
    const auto meta = sxg::sgp2::Metadata::parse(bytes);
    std::vector<uint8_t> wave(128, 0);
    for (size_t f = 2; f < 36; ++f) {
        const double phase = 2.0 * 3.14159265358979323846 *
                             static_cast<double>((f - 2) % 32) / 32.0;
        const int16_t value =
            static_cast<int16_t>(12000.0 * std::sin(phase));
        wave[f * 2] = static_cast<uint8_t>(value & 0xFF);
        wave[f * 2 + 1] = static_cast<uint8_t>((value >> 8) & 0xFF);
    }
    auto render = [&](bool enabled, bool cc84) {
        sxg::Sgp2Engine engine;
        engine.configure(meta, wave, 44100, 32);
        engine.control_change(0, 91, 0);
        engine.control_change(0, 93, 0);
        if (enabled) {
            engine.control_change(0, 65, 127);
            engine.control_change(0, 5, 32);
        }
        REQUIRE(engine.note_on(0, 48, 100));
        engine.all_sound_off();
        if (cc84) {
            engine.control_change(0, 84, 60);
        }
        REQUIRE(engine.note_on(0, 60, 100));
        std::vector<int16_t> pcm(12288 * 2, 0);
        REQUIRE(engine.render_block(12288, pcm.data()));
        return pcm;
    };
    auto crossings = [](const std::vector<int16_t>& pcm, int start, int len) {
        int count = 0;
        for (int i = start + 1; i < start + len; ++i) {
            const int cu = pcm[static_cast<size_t>(i) * 2];
            const int prev = pcm[static_cast<size_t>(i - 1) * 2];
            if (prev < 0 && cu >= 0) {
                ++count;
            }
        }
        return count;
    };
    const auto gliding = render(true, false);
    const auto direct = render(false, false);
    const auto reset_source = render(true, true);
    const int glide_early = crossings(gliding, 256, 1024);
    const int direct_early = crossings(direct, 256, 1024);
    REQUIRE(glide_early * 3 < direct_early * 2);
    REQUIRE(crossings(reset_source, 256, 1024) + 2 >= direct_early);
    // CC5=32 (speed 95) reaches the target within ~0.18 s (7800 frames).
    const int glide_late = crossings(gliding, 10000, 1024);
    const int direct_late = crossings(direct, 10000, 1024);
    REQUIRE(std::abs(glide_late - direct_late) <= 4);
}

TEST_CASE("SGP2 canonical wave bank feeds the engine and preserves sample metadata") {
    const auto meta = sxg::sgp2::Metadata::parse(make_metadata());
    std::vector<uint8_t> wave(64, 0);
    for (size_t f = 2; f < 8; ++f) {
        const int16_t value = static_cast<int16_t>(1000 + 300 * f);
        wave[f * 2] = static_cast<uint8_t>(value & 0xFF);
        wave[f * 2 + 1] = static_cast<uint8_t>((value >> 8) & 0xFF);
    }
    auto bank = sxg::bank::WaveBank::from_sgp2(meta, wave);
    REQUIRE(bank.samples.size() == 1);
    REQUIRE(bank.samples[0].start_frame == 2);
    REQUIRE(bank.samples[0].end_frame == 8);
    REQUIRE(bank.samples[0].root_key == 60);
    REQUIRE(bank.read_s16(2) == 1600);
    REQUIRE(bank.stage1.empty());

    sxg::Sgp2Engine engine;
    engine.configure(meta, std::move(bank), 44100, 32);
    REQUIRE(engine.ready());
    engine.control_change(0, 91, 0);
    REQUIRE(engine.note_on(0, 60, 100));
    std::vector<int16_t> pcm(16 * 2, 0);
    REQUIRE(engine.render_block(16, pcm.data()));
    bool nonzero = false;
    for (int16_t v : pcm) {
        if (v != 0) nonzero = true;
    }
    REQUIRE(nonzero);
}

TEST_CASE("SGP2 RPN pitch bend sensitivity changes the bend range") {
    const auto meta = sxg::sgp2::Metadata::parse(make_metadata());
    std::vector<uint8_t> wave(64, 0);
    for (size_t f = 2; f < 8; ++f) {
        const int16_t value = static_cast<int16_t>(3000 + 700 * f);
        wave[f * 2] = static_cast<uint8_t>(value & 0xFF);
        wave[f * 2 + 1] = static_cast<uint8_t>((value >> 8) & 0xFF);
    }
    sxg::Sgp2Engine narrow;
    sxg::Sgp2Engine wide;
    narrow.configure(meta, wave, 44100, 32);
    wide.configure(meta, wave, 44100, 32);
    wide.control_change(0, 101, 0);  // RPN MSB
    wide.control_change(0, 100, 0);  // RPN LSB: pitch bend sensitivity
    wide.control_change(0, 6, 12);   // +12 semitones
    wide.control_change(0, 38, 0);
    narrow.pitch_bend(0, 0x7F, 0x7F);
    wide.pitch_bend(0, 0x7F, 0x7F);
    REQUIRE(narrow.note_on(0, 60, 100));
    REQUIRE(wide.note_on(0, 60, 100));
    std::vector<int16_t> a(64 * 2, 0), b(64 * 2, 0);
    narrow.render_block(64, a.data());
    wide.render_block(64, b.data());
    REQUIRE(a != b);

    // The opt-in extended flag raises the RPN 0/0 clamp from 24 to 127.
    sxg::Sgp2Engine extended;
    extended.configure(meta, wave, 44100, 32);
    extended.set_allow_extended_pitch_bend(true);
    extended.control_change(0, 101, 0);
    extended.control_change(0, 100, 0);
    extended.control_change(0, 6, 36);
    extended.pitch_bend(0, 0x7F, 0x7F);
    REQUIRE(extended.note_on(0, 60, 100));
    std::vector<int16_t> c(64 * 2, 0);
    extended.render_block(64, c.data());
    REQUIRE(c != b);

    // RPN 00 02 coarse tuning is centered at MSB 64; default clamp +/-24
    // matches the reference, while the extended flag allows +36.
    sxg::Sgp2Engine coarse_default;
    sxg::Sgp2Engine coarse_extended;
    coarse_default.configure(meta, wave, 44100, 32);
    coarse_extended.configure(meta, wave, 44100, 32);
    coarse_extended.set_allow_extended_pitch_bend(true);
    for (auto* e : {&coarse_default, &coarse_extended}) {
        e->control_change(0, 101, 0);
        e->control_change(0, 100, 2);
        e->control_change(0, 6, 100);  // MSB 100 = +36 semitones
        e->control_change(0, 38, 0);
        REQUIRE(e->note_on(0, 60, 100));
    }
    std::vector<int16_t> d1(64 * 2, 0), d2(64 * 2, 0);
    coarse_default.render_block(64, d1.data());
    coarse_extended.render_block(64, d2.data());
    REQUIRE(d1 != d2);
}

TEST_CASE("SGP2 RPN and NRPN selectors mutually cancel arming") {
    auto bytes = make_metadata();
    auto le32_at = [&](size_t off) {
        return static_cast<uint32_t>(bytes[off]) |
               (static_cast<uint32_t>(bytes[off + 1]) << 8) |
               (static_cast<uint32_t>(bytes[off + 2]) << 16) |
               (static_cast<uint32_t>(bytes[off + 3]) << 24);
    };
    const size_t sample_off = le32_at(0x18 + 6 * 4);
    bytes[sample_off + 6] = 0x00;  // loop the sample
    put_le32(bytes, sample_off + 16, 32);  // 32-frame loop
    const auto meta = sxg::sgp2::Metadata::parse(bytes);
    std::vector<uint8_t> wave(128, 0);
    for (size_t f = 2; f < 36; ++f) {
        const double phase = 2.0 * 3.14159265358979323846 *
                             static_cast<double>((f - 2) % 32) / 32.0;
        const int16_t value =
            static_cast<int16_t>(12000.0 * std::sin(phase));
        wave[f * 2] = static_cast<uint8_t>(value & 0xFF);
        wave[f * 2 + 1] = static_cast<uint8_t>((value >> 8) & 0xFF);
    }
    auto render = [&](auto setup) {
        sxg::Sgp2Engine engine;
        engine.configure(meta, wave, 44100, 32);
        setup(engine);
        engine.pitch_bend(0, 0x7F, 0x7F);
        REQUIRE(engine.note_on(0, 60, 100));
        std::vector<int16_t> pcm(256 * 2, 0);
        REQUIRE(engine.render_block(256, pcm.data()));
        return pcm;
    };
    auto arm_rpn = [](sxg::Sgp2Engine& engine, int msb, int lsb) {
        engine.control_change(0, 101, msb);
        engine.control_change(0, 100, lsb);
    };
    auto write_rpn_range = [&](sxg::Sgp2Engine& engine, int range) {
        arm_rpn(engine, 0, 0);
        engine.control_change(0, 6, range);
        engine.control_change(0, 38, 0);
    };
    const auto baseline = render([&](sxg::Sgp2Engine& engine) {
        write_rpn_range(engine, 12);
    });
    // A complete NRPN selection must clear RPN 0/0 so the next CC6/CC38
    // (intended for the NRPN effect) cannot change pitch-bend sensitivity.
    const auto after_full_nrpn = render([&](sxg::Sgp2Engine& engine) {
        write_rpn_range(engine, 12);
        engine.control_change(0, 99, 1);
        engine.control_change(0, 98, 0x64);
        engine.control_change(0, 6, 127);
        engine.control_change(0, 38, 0);
    });
    REQUIRE(after_full_nrpn == baseline);
    // The first NRPN selector byte alone clears the RPN selector.
    const auto after_partial_nrpn = render([&](sxg::Sgp2Engine& engine) {
        write_rpn_range(engine, 12);
        engine.control_change(0, 99, 1);
        engine.control_change(0, 6, 127);
    });
    REQUIRE(after_partial_nrpn == baseline);
    // A fresh RPN MSB without its LSB must not arm RPN 0/0.
    const auto default_render = render([](sxg::Sgp2Engine&) {});
    const auto incomplete_rpn = render([&](sxg::Sgp2Engine& engine) {
        engine.control_change(0, 101, 0);
        engine.control_change(0, 6, 127);
    });
    REQUIRE(incomplete_rpn == default_render);
    // Switching from NRPN back to a complete RPN pair re-arms RPN 0/0.
    const auto rearmed_rpn = render([&](sxg::Sgp2Engine& engine) {
        engine.control_change(0, 99, 1);
        engine.control_change(0, 98, 0x64);
        engine.control_change(0, 6, 127);
        write_rpn_range(engine, 12);
    });
    REQUIRE(rearmed_rpn == baseline);
}

TEST_CASE("SGP2 missing XG RPN and optional NRPN handlers are no-ops") {
    const auto meta = sxg::sgp2::Metadata::parse(make_metadata());
    std::vector<uint8_t> wave(64, 0);
    for (size_t f = 2; f < 8; ++f) {
        const int16_t value = static_cast<int16_t>(4000 + 600 * f);
        wave[f * 2] = static_cast<uint8_t>(value & 0xFF);
        wave[f * 2 + 1] = static_cast<uint8_t>((value >> 8) & 0xFF);
    }
    auto render = [&](bool send_handlers) {
        sxg::Sgp2Engine engine;
        engine.configure(meta, wave, 44100, 32);
        if (send_handlers) {
            auto arm_rpn = [&](int msb, int lsb) {
                engine.control_change(0, 101, msb);
                engine.control_change(0, 100, lsb);
            };
            for (int lsb : {3, 4, 5}) {
                arm_rpn(0, lsb);
                engine.control_change(0, 6, 127);
                engine.control_change(0, 38, 0);
            }
            auto send_nrpn = [&](int channel, int msb, int lsb, int value) {
                engine.control_change(channel, 99, msb);
                engine.control_change(channel, 98, lsb);
                engine.control_change(channel, 6, value);
            };
            for (int lsb : {0x24, 0x25, 0x30, 0x31, 0x32, 0x33, 0x34, 0x35,
                            0x36, 0x37, 0x38, 0x39, 0x3A, 0x3B, 0x3C, 0x3D,
                            0x3E, 0x3F}) {
                send_nrpn(0, 1, lsb, 127);
            }
            for (int msb : {0x24, 0x25, 0x30, 0x31, 0x32, 0x33, 0x34, 0x35,
                            0x36, 0x37, 0x38, 0x39, 0x3A, 0x3B, 0x3C, 0x3D,
                            0x3E, 0x3F, 0x40, 0x41}) {
                send_nrpn(0, msb, 60, 127);
            }
        }
        engine.control_change(0, 91, 0);
        engine.control_change(0, 93, 0);
        REQUIRE(engine.note_on(0, 60, 100));
        std::vector<int16_t> pcm(128 * 2, 0);
        REQUIRE(engine.render_block(128, pcm.data()));
        return pcm;
    };
    const auto baseline = render(false);
    const auto with_handlers = render(true);
    REQUIRE(with_handlers == baseline);
}

TEST_CASE("SGP2 channel 10 keeps its drum bank by default") {
    const auto meta = sxg::sgp2::Metadata::parse(make_fallback_metadata());
    std::vector<uint8_t> wave(128, 0);
    for (size_t f = 2; f < 8; ++f) {
        const int16_t value = static_cast<int16_t>(12000 + 500 * f);
        wave[f * 2] = static_cast<uint8_t>(value & 0xFF);
        wave[f * 2 + 1] = static_cast<uint8_t>((value >> 8) & 0xFF);
    }

    // Bank 0/0 program 0 is voice 0 (key 50); bank 127/0 program 0 is
    // drum voice 8 (key 58). A melodic bank select on channel 10 must stay
    // on the drum bank unless the config.ini opt-in is enabled.
    sxg::Sgp2Engine default_engine;
    default_engine.configure(meta, wave, 44100, 32);
    default_engine.control_change(9, 0, 0);
    default_engine.control_change(9, 32, 0);
    default_engine.program_change(9, 0);
    REQUIRE(default_engine.note_on(9, 58, 100));
    default_engine.all_sound_off();
    REQUIRE_FALSE(default_engine.note_on(9, 50, 100));

    sxg::Sgp2Engine melodic_engine;
    melodic_engine.configure(meta, wave, 44100, 32);
    melodic_engine.set_xg_channel10_melodic_bank_select(true);
    melodic_engine.control_change(9, 0, 0);
    melodic_engine.control_change(9, 32, 0);
    melodic_engine.program_change(9, 0);
    REQUIRE(melodic_engine.note_on(9, 50, 100));
    melodic_engine.all_sound_off();
    REQUIRE_FALSE(melodic_engine.note_on(9, 58, 100));
}

TEST_CASE("SGP2 GS non-reset DT1 SysEx does not reset the engine") {
    auto bytes = make_metadata();
    auto le32_at = [&](size_t off) {
        return static_cast<uint32_t>(bytes[off]) |
               (static_cast<uint32_t>(bytes[off + 1]) << 8) |
               (static_cast<uint32_t>(bytes[off + 2]) << 16) |
               (static_cast<uint32_t>(bytes[off + 3]) << 24);
    };
    bytes[le32_at(0x18 + 6 * 4) + 6] = 0x00;  // stored loop
    const auto meta = sxg::sgp2::Metadata::parse(bytes);
    std::vector<uint8_t> wave(128, 0);
    for (size_t f = 2; f < 8; ++f) {
        const int16_t value = static_cast<int16_t>(12000);
        wave[f * 2] = static_cast<uint8_t>(value & 0xFF);
        wave[f * 2 + 1] = static_cast<uint8_t>((value >> 8) & 0xFF);
    }
    sxg::Sgp2Engine engine;
    engine.configure(meta, wave, 44100, 32);
    engine.control_change(0, 91, 0);
    engine.control_change(0, 93, 0);
    engine.program_change(0, 0);
    REQUIRE(engine.note_on(0, 60, 100));
    std::vector<int16_t> pcm(128 * 2, 0);
    engine.render_block(128, pcm.data());
    REQUIRE(engine.active_voice_count() == 1);
    // GS part tone-modify SysEx (40 01 30 ..) must be ignored as a patch
    // reset, not tear down the sounding voice.
    engine.sysex({0xF0, 0x41, 0x10, 0x42, 0x12, 0x40, 0x01, 0x30,
                  0x05, 0x0A, 0xF7});
    std::fill(pcm.begin(), pcm.end(), 0);
    engine.render_block(128, pcm.data());
    REQUIRE(engine.active_voice_count() == 1);
    bool nonzero = false;
    for (int16_t v : pcm) {
        if (v != 0) {
            nonzero = true;
            break;
        }
    }
    REQUIRE(nonzero);
    // A real GS reset still clears the voice and enters GS mode.
    engine.sysex({0xF0, 0x41, 0x10, 0x42, 0x12, 0x40, 0x00,
                  0x7F, 0x00, 0x41, 0xF7});
    REQUIRE(engine.active_voice_count() == 0);
}

TEST_CASE("SGP2 GS rhythm parts, master volume, and drum setup overrides") {
    const auto fallback_meta =
        sxg::sgp2::Metadata::parse(make_fallback_metadata());
    std::vector<uint8_t> wave(128, 0);
    for (size_t f = 2; f < 8; ++f) {
        const int16_t value = static_cast<int16_t>(12000);
        wave[f * 2] = static_cast<uint8_t>(value & 0xFF);
        wave[f * 2 + 1] = static_cast<uint8_t>((value >> 8) & 0xFF);
    }
    sxg::Sgp2Engine engine;
    engine.configure(fallback_meta, wave, 44100, 32);
    engine.sysex({0xF0, 0x41, 0x10, 0x42, 0x12, 0x40, 0x00,
                  0x7F, 0x00, 0x41, 0xF7});
    // GS part block mid 0x12 = channel 1; setting Use for Rhythm Part=1
    // makes PC25 resolve to bank 120/0 program 25 (drum voice 11, key 61).
    engine.sysex({0xF0, 0x41, 0x10, 0x42, 0x12, 0x40, 0x12,
                  0x15, 0x01, 0x00, 0xF7});
    engine.program_change(1, 25);
    REQUIRE(engine.note_on(1, 61, 100));
    engine.all_sound_off();
    REQUIRE_FALSE(engine.note_on(1, 51, 100));

    // GS master volume 40 00 04 uses the quadratic level response.
    const auto melodic_meta = sxg::sgp2::Metadata::parse(make_metadata());
    sxg::Sgp2Engine mv_engine;
    mv_engine.configure(melodic_meta, wave, 44100, 32);
    mv_engine.control_change(0, 91, 0);
    mv_engine.control_change(0, 93, 0);
    REQUIRE(mv_engine.note_on(0, 60, 100));
    std::vector<int16_t> a(256 * 2, 0), b(256 * 2, 0);
    mv_engine.render_block(256, a.data());
    mv_engine.sysex({0xF0, 0x41, 0x10, 0x42, 0x12, 0x40, 0x00,
                     0x04, 0x40, 0x00, 0xF7});
    mv_engine.render_block(256, b.data());
    auto energy = [](const std::vector<int16_t>& pcm) {
        double sum = 0.0;
        for (int16_t v : pcm) sum += static_cast<double>(v) * v;
        return sum;
    };
    REQUIRE(energy(b) < energy(a) * 0.4);

    // GS drum setup alt group: map 0, parameter 3 (Alt Group), note 60.
    sxg::Sgp2Engine drum_engine;
    drum_engine.configure(fallback_meta, wave, 44100, 32);
    drum_engine.sysex({0xF0, 0x41, 0x10, 0x42, 0x12, 0x40, 0x00,
                       0x7F, 0x00, 0x41, 0xF7});
    // Reference order: a drum patch commit resets the active drum-setup
    // table (sub_10026AA0/sub_1001B350), so send GS drum setup after it.
    drum_engine.program_change(9, 0);
    drum_engine.sysex({0xF0, 0x41, 0x10, 0x42, 0x12, 0x41, 0x03,
                       0x3C, 0x01, 0x00, 0xF7});
    REQUIRE(drum_engine.note_on(9, 60, 100));
    REQUIRE(drum_engine.note_on(9, 60, 100));
    REQUIRE(drum_engine.active_voice_count(9, 60) == 1);
}

TEST_CASE("SGP2 CC72/73/75 control amplitude envelope time rates") {
    auto base_bytes = make_metadata();
    auto le32_at = [&](size_t off) {
        return static_cast<uint32_t>(base_bytes[off]) |
               (static_cast<uint32_t>(base_bytes[off + 1]) << 8) |
               (static_cast<uint32_t>(base_bytes[off + 2]) << 16) |
               (static_cast<uint32_t>(base_bytes[off + 3]) << 24);
    };
    const size_t sample_off = le32_at(0x18 + 6 * 4);
    const size_t sec8 = le32_at(0x18 + 8 * 4);
    base_bytes.resize(sec8 + 18u * 79u * 24u, 0);
    base_bytes[sample_off + 6] = 0x00;  // stored loop so the voice sustains
    const auto base_meta = sxg::sgp2::Metadata::parse(base_bytes);
    const size_t sub_off = base_meta.param_sub_block(0);
    REQUIRE(sub_off != 0);
    REQUIRE(sub_off + 11 <= base_bytes.size());

    std::vector<uint8_t> wave(128, 0);
    for (size_t f = 2; f < 8; ++f) {
        const int16_t value = static_cast<int16_t>(12000);
        wave[f * 2] = static_cast<uint8_t>(value & 0xFF);
        wave[f * 2 + 1] = static_cast<uint8_t>((value >> 8) & 0xFF);
    }
    auto make_engine = [&](int attack_rate, int decay_rate,
                           int release_rate, int decay_target,
                           int sustain_level, int attack_time,
                           int decay_time, int release_time) {
        auto bytes = base_bytes;
        bytes[sub_off + 1] = static_cast<uint8_t>(attack_rate);
        bytes[sub_off + 2] = static_cast<uint8_t>(decay_rate);
        bytes[sub_off + 3] = static_cast<uint8_t>(decay_rate);
        bytes[sub_off + 5] = static_cast<uint8_t>(release_rate);
        bytes[sub_off + 7] = 255;  // start silent before attack
        bytes[sub_off + 8] = 0;    // full scale attack target
        bytes[sub_off + 9] = static_cast<uint8_t>(decay_target);
        bytes[sub_off + 10] = static_cast<uint8_t>(sustain_level);
        const auto meta = sxg::sgp2::Metadata::parse(bytes);
        sxg::Sgp2Engine engine;
        engine.configure(meta, wave, 44100, 32);
        engine.control_change(0, 91, 0);
        engine.control_change(0, 93, 0);
        engine.control_change(0, 73, attack_time);
        engine.control_change(0, 75, decay_time);
        engine.control_change(0, 72, release_time);
        return engine;
    };
    auto render_rms = [&](sxg::Sgp2Engine& engine, int frames,
                          bool note_off_first) {
        if (note_off_first) {
            engine.note_off(0, 60);
        }
        std::vector<int16_t> pcm(static_cast<size_t>(frames) * 2, 0);
        engine.render_block(frames, pcm.data());
        double sum = 0.0;
        for (int16_t v : pcm) {
            sum += static_cast<double>(v) * v;
        }
        return std::sqrt(sum / static_cast<double>(pcm.size()));
    };

    // CC73=0 produces a fast attack; CC73=127 caps attack rate at 3
    // (kSgp2Cc73AttackLimit[63]) for a much slower rise.
    sxg::Sgp2Engine fast_attack =
        make_engine(50, 60, 60, 0, 0, 0, 64, 64);
    sxg::Sgp2Engine slow_attack =
        make_engine(50, 60, 60, 0, 0, 127, 64, 64);
    REQUIRE(fast_attack.note_on(0, 60, 100));
    REQUIRE(slow_attack.note_on(0, 60, 100));
    REQUIRE(render_rms(fast_attack, 256, false) >
            render_rms(slow_attack, 256, false));

    // CC75=0 shortens the decay (higher rate index) while CC75=127 extends
    // it; compare energy during the decay stage.
    sxg::Sgp2Engine fast_decay =
        make_engine(126, 127, 60, 0, 160, 0, 0, 64);
    sxg::Sgp2Engine slow_decay =
        make_engine(126, 127, 60, 0, 160, 0, 127, 64);
    REQUIRE(fast_decay.note_on(0, 60, 100));
    REQUIRE(slow_decay.note_on(0, 60, 100));
    render_rms(fast_decay, 1024, false);
    render_rms(slow_decay, 1024, false);
    REQUIRE(render_rms(slow_decay, 512, false) >
            render_rms(fast_decay, 512, false));

    // CC72=0 has a fast release (index 110 here); CC72=127 maps the release
    // toward the low index 26 limit, keeping a longer tail after Note Off.
    sxg::Sgp2Engine fast_release =
        make_engine(126, 127, 60, 0, 0, 0, 64, 0);
    sxg::Sgp2Engine slow_release =
        make_engine(126, 127, 60, 0, 0, 0, 64, 127);
    REQUIRE(fast_release.note_on(0, 60, 100));
    REQUIRE(slow_release.note_on(0, 60, 100));
    render_rms(fast_release, 256, false);
    render_rms(slow_release, 256, false);
    REQUIRE(render_rms(slow_release, 1024, true) >
            render_rms(fast_release, 1024, true));

    // Mid-note CC72 changes refresh the active voice's release rate too.
    sxg::Sgp2Engine live_release =
        make_engine(126, 127, 60, 0, 0, 0, 64, 64);
    REQUIRE(live_release.note_on(0, 60, 100));
    render_rms(live_release, 256, false);
    live_release.control_change(0, 72, 127);
    REQUIRE(render_rms(live_release, 1024, true) > 0.0);
}

TEST_CASE("SGP2 CC121 preserves CC71-C75 sound controllers") {
    const auto meta = sxg::sgp2::Metadata::parse(make_filter_metadata());
    std::vector<uint8_t> wave(128, 0);
    for (size_t f = 2; f < 40; ++f) {
        const int16_t value = static_cast<int16_t>(
            (static_cast<int>(f) % 2 == 0 ? 1 : -1) * (2000 + 300 * f));
        wave[f * 2] = static_cast<uint8_t>(value & 0xFF);
        wave[f * 2 + 1] = static_cast<uint8_t>((value >> 8) & 0xFF);
    }
    auto render = [&](bool reset) {
        sxg::Sgp2Engine engine;
        engine.configure(meta, wave, 44100, 32);
        // Non-default channel volume/pan and effect sends also survive CC121.
        engine.control_change(0, 7, 91);
        engine.control_change(0, 10, 92);
        engine.control_change(0, 91, 94);
        engine.control_change(0, 93, 95);
        // Non-default sound-controller values: filter resonance/cutoff,
        // attack/decay/release times and vibrato rate/depth/delay.
        for (int cc = 71; cc <= 78; ++cc) {
            engine.control_change(0, cc, 0);
        }
        if (reset) engine.control_change(0, 121, 0);
        REQUIRE(engine.note_on(0, 60, 100));
        std::vector<int16_t> pcm(4096 * 2, 0);
        REQUIRE(engine.render_block(4096, pcm.data()));
        return pcm;
    };
    const auto preserved = render(false);
    const auto after_cc121 = render(true);
    REQUIRE(preserved == after_cc121);
    CHECK(std::any_of(preserved.begin(), preserved.end(),
                      [](int16_t sample) { return sample != 0; }));
}

TEST_CASE("SGP2 CC73 start level and LFO amplitude preserve attack shape") {
    auto base_bytes = make_metadata();
    auto le32_at = [&](size_t off) {
        return static_cast<uint32_t>(base_bytes[off]) |
               (static_cast<uint32_t>(base_bytes[off + 1]) << 8) |
               (static_cast<uint32_t>(base_bytes[off + 2]) << 16) |
               (static_cast<uint32_t>(base_bytes[off + 3]) << 24);
    };
    const size_t sample_off = le32_at(0x18 + 6 * 4);
    base_bytes[sample_off + 6] = 0x00;
    put_le32(base_bytes, sample_off + 16, 32);
    const auto base_meta = sxg::sgp2::Metadata::parse(base_bytes);
    const size_t sub_off = base_meta.param_sub_block(0);
    const size_t leaf_off = base_meta.param_leaf_block(0);
    REQUIRE(sub_off != 0);
    REQUIRE(leaf_off != 0);
    REQUIRE(leaf_off + 40 <= base_bytes.size());
    std::vector<uint8_t> wave(128, 0);
    for (size_t f = 2; f < 36; ++f) {
        const double phase = 2.0 * 3.14159265358979323846 *
                             static_cast<double>((f - 2) % 32) / 32.0;
        const int16_t value =
            static_cast<int16_t>(12000.0 * std::sin(phase));
        wave[f * 2] = static_cast<uint8_t>(value & 0xFF);
        wave[f * 2 + 1] = static_cast<uint8_t>((value >> 8) & 0xFF);
    }
    auto make_engine = [&](int attack_rate, int attack_time,
                           bool lfo_amp_depth) {
        auto bytes = base_bytes;
        bytes[sub_off + 1] = static_cast<uint8_t>(attack_rate);
        bytes[sub_off + 2] = 127;
        bytes[sub_off + 3] = 127;
        bytes[sub_off + 4] = 0;
        bytes[sub_off + 5] = 127;
        bytes[sub_off + 7] = 255;
        bytes[sub_off + 8] = 0;
        bytes[sub_off + 9] = 0;
        bytes[sub_off + 10] = 0;
        bytes[leaf_off + 0] = 0x06;  // triangle LFO descriptor
        bytes[leaf_off + 1] = 75;
        bytes[leaf_off + 2] = 0;
        bytes[leaf_off + 3] = lfo_amp_depth ? 4 : 0;
        for (size_t i = 4; i < 16; ++i) {
            bytes[leaf_off + i] = 0;
        }
        const auto meta = sxg::sgp2::Metadata::parse(bytes);
        sxg::Sgp2Engine engine;
        engine.configure(meta, wave, 44100, 32);
        engine.control_change(0, 91, 0);
        engine.control_change(0, 93, 0);
        engine.control_change(0, 73, attack_time);
        return engine;
    };
    auto rms = [](const std::vector<int16_t>& pcm) {
        double sum = 0.0;
        for (int16_t v : pcm) {
            sum += static_cast<double>(v) * v;
        }
        return std::sqrt(sum / static_cast<double>(pcm.size()));
    };
    // A raw attack index of 128 chooses start level [8] at CC73=64, but
    // CC73=80 maps it to the table limit 43, which must switch to start
    // level [7] before the clamp to 126.
    auto fast_start = make_engine(128, 64, false);
    auto slow_start = make_engine(128, 80, false);
    REQUIRE(fast_start.note_on(0, 60, 100));
    REQUIRE(slow_start.note_on(0, 60, 100));
    std::vector<int16_t> fast_pcm(256 * 2, 0), slow_pcm(256 * 2, 0);
    REQUIRE(fast_start.render_block(256, fast_pcm.data()));
    REQUIRE(slow_start.render_block(256, slow_pcm.data()));
    REQUIRE(rms(fast_pcm) > rms(slow_pcm) * 2.0);

    // With an element amplitude LFO, the attack still has to follow the
    // linearized attack gain instead of being replaced by an attenuation
    // conversion of the current envelope level.
    auto lfo_attack = make_engine(50, 80, true);
    auto plain_attack = make_engine(50, 80, false);
    REQUIRE(lfo_attack.note_on(0, 60, 100));
    REQUIRE(plain_attack.note_on(0, 60, 100));
    std::vector<int16_t> lfo_pcm(8192 * 2, 0), plain_pcm(8192 * 2, 0);
    REQUIRE(lfo_attack.render_block(8192, lfo_pcm.data()));
    REQUIRE(plain_attack.render_block(8192, plain_pcm.data()));
    REQUIRE(rms(plain_pcm) > 0.0);
    REQUIRE(rms(lfo_pcm) > rms(plain_pcm) * 0.15);
}

TEST_CASE("SGP2 default vibrato delay honors element LFO delay") {
    auto bytes = make_looping_metadata();
    auto base_meta = sxg::sgp2::Metadata::parse(bytes);
    const size_t leaf_off = base_meta.param_leaf_block(0);
    REQUIRE(leaf_off != 0);
    REQUIRE(leaf_off + 16 <= bytes.size());
    bytes[leaf_off + 0] = 0x06;  // triangle LFO
    bytes[leaf_off + 1] = 75;    // period index
    bytes[leaf_off + 2] = 0;
    bytes[leaf_off + 3] = 0;     // amp depth
    bytes[leaf_off + 4] = 5;     // pitch depth
    bytes[leaf_off + 5] = 0;
    bytes[leaf_off + 6] = 0;
    bytes[leaf_off + 7] = 0;
    bytes[leaf_off + 8] = 32;    // 32 * 10 ms leaf delay
    bytes[leaf_off + 9] = 0x80;  // fade enable for pitch depth
    bytes[leaf_off + 10] = 0;
    bytes[leaf_off + 11] = 0;    // immediate fade after delay
    for (size_t i = 12; i < 16; ++i) bytes[leaf_off + i] = 0;
    const auto meta = sxg::sgp2::Metadata::parse(bytes);
    std::vector<uint8_t> wave(128, 0);
    for (size_t f = 2; f < 36; ++f) {
        const double phase = 2.0 * 3.14159265358979323846 *
                             static_cast<double>((f - 2) % 32) / 32.0;
        const int16_t value =
            static_cast<int16_t>(12000.0 * std::sin(phase));
        wave[f * 2] = static_cast<uint8_t>(value & 0xFF);
        wave[f * 2 + 1] = static_cast<uint8_t>((value >> 8) & 0xFF);
    }
    auto render = [&](int cc78) {
        sxg::Sgp2Engine engine;
        engine.configure(meta, wave, 44100, 32);
        engine.control_change(0, 91, 0);
        engine.control_change(0, 93, 0);
        if (cc78 >= 0) engine.control_change(0, 78, cc78);
        engine.control_change(0, 99, 1);
        engine.control_change(0, 98, 9);
        engine.control_change(0, 6, 127);
        REQUIRE(engine.note_on(0, 60, 100));
        std::vector<int16_t> pcm(16384 * 2, 0);
        REQUIRE(engine.render_block(16384, pcm.data()));
        return pcm;
    };
    const auto default_pcm = render(-1);
    const auto cc78_64 = render(64);
    const auto cc78_0 = render(0);
    bool nonzero = false;
    for (int16_t v : default_pcm) {
        if (v != 0) nonzero = true;
    }
    REQUIRE(nonzero);
    // XG default CC78 = 64 leaves the leaf delay intact; CC78 = 0 clamps it
    // down to the 1-unit minimum so modulation starts within 10 ms.
    REQUIRE(default_pcm == cc78_64);
    REQUIRE(default_pcm != cc78_0);
    bool early_diff = false;
    for (size_t i = 0; i < 8192 * 2; ++i) {
        if (default_pcm[i] != cc78_0[i]) {
            early_diff = true;
            break;
        }
    }
    REQUIRE(early_diff);
}

TEST_CASE("SGP2 mono mode reuses voice slots and restores the previous key") {
    auto bytes = make_metadata();
    auto le32_at = [&](size_t off) {
        return static_cast<uint32_t>(bytes[off]) |
               (static_cast<uint32_t>(bytes[off + 1]) << 8) |
               (static_cast<uint32_t>(bytes[off + 2]) << 16) |
               (static_cast<uint32_t>(bytes[off + 3]) << 24);
    };
    const size_t sample_off = le32_at(0x18 + 6 * 4);
    bytes[sample_off + 6] = 0x00;
    put_le32(bytes, sample_off + 16, 32);
    {
        const auto probe = sxg::sgp2::Metadata::parse(bytes);
        const uint32_t sub_off = probe.param_sub_block(0);
        if (sub_off != 0 && sub_off + 6 <= bytes.size()) {
            bytes[sub_off + 5] = 120;  // fast release rate index
        }
    }
    const auto meta = sxg::sgp2::Metadata::parse(bytes);
    std::vector<uint8_t> wave(128, 0);
    for (size_t f = 2; f < 36; ++f) {
        const double phase = 2.0 * 3.14159265358979323846 *
                             static_cast<double>((f - 2) % 32) / 32.0;
        const int16_t value =
            static_cast<int16_t>(12000.0 * std::sin(phase));
        wave[f * 2] = static_cast<uint8_t>(value & 0xFF);
        wave[f * 2 + 1] = static_cast<uint8_t>((value >> 8) & 0xFF);
    }
    sxg::Sgp2Engine engine;
    engine.configure(meta, wave, 44100, 32);
    engine.control_change(0, 91, 0);
    engine.control_change(0, 93, 0);
    engine.control_change(0, 126, 1);  // mono
    engine.control_change(0, 65, 127);
    engine.control_change(0, 5, 32);
    REQUIRE(engine.note_on(0, 48, 100));
    REQUIRE(engine.active_voice_count() == 1);
    REQUIRE(engine.active_voice_count(0, 48) == 1);
    // A new key stops the old mono voice and starts the new zone layers in
    // the part's saved mono slot(s).
    REQUIRE(engine.note_on(0, 60, 100));
    REQUIRE(engine.active_voice_count() == 1);
    REQUIRE(engine.active_voice_count(0, 60) == 1);
    REQUIRE(engine.active_voice_count(0, 48) == 0);
    // Releasing the current key restores the highest still-held key.
    engine.note_off(0, 60);
    REQUIRE(engine.active_voice_count() == 1);
    REQUIRE(engine.active_voice_count(0, 48) == 1);
    REQUIRE(engine.active_voice_count(0, 60) == 0);
    // Releasing an older held key does not disturb the current key.
    REQUIRE(engine.note_on(0, 60, 100));
    engine.note_off(0, 48);
    REQUIRE(engine.active_voice_count() == 1);
    REQUIRE(engine.active_voice_count(0, 60) == 1);
    engine.note_off(0, 60);
    // The last mono key enters the normal amplitude-envelope release phase
    // instead of cutting the voice immediately.
    REQUIRE(engine.active_voice_count() == 1);
    REQUIRE(engine.active_voice_count(0, 60) == 1);
    // A following mono Note On starts a fresh voice in the saved slot and
    // does not retune the release tail.
    REQUIRE(engine.note_on(0, 72, 100));
    REQUIRE(engine.active_voice_count(0, 72) == 1);
    REQUIRE(engine.active_voice_count(0, 60) == 0);
    // Release completion deallocates the voice slot for reuse.
    engine.note_off(0, 72);
    REQUIRE(engine.active_voice_count() == 1);
    std::vector<int16_t> release_pcm(512 * 2, 0);
    for (int block = 0; block < 16 && engine.active_voice_count() != 0;
         ++block) {
        engine.render_block(512, release_pcm.data());
    }
    CHECK(engine.active_voice_count() == 0);
    REQUIRE(engine.note_on(0, 84, 100));
    CHECK(engine.active_voice_count(0, 84) == 1);

    // The held-note return uses portamento from the released pitch.
    sxg::Sgp2Engine glide;
    glide.configure(meta, wave, 44100, 32);
    glide.control_change(0, 91, 0);
    glide.control_change(0, 93, 0);
    glide.control_change(0, 126, 1);
    glide.control_change(0, 65, 127);
    glide.control_change(0, 5, 32);
    REQUIRE(glide.note_on(0, 48, 100));
    std::vector<int16_t> warmup(2048 * 2, 0);
    glide.render_block(2048, warmup.data());
    REQUIRE(glide.note_on(0, 60, 100));
    std::vector<int16_t> high(12288 * 2, 0);
    glide.render_block(12288, high.data());
    glide.note_off(0, 60);
    auto crossings = [](const std::vector<int16_t>& pcm) {
        int count = 0;
        for (size_t i = 1; i < pcm.size() / 2; ++i) {
            if (pcm[(i - 1) * 2] < 0 && pcm[i * 2] >= 0) ++count;
        }
        return count;
    };
    std::vector<int16_t> early(512 * 2, 0);
    glide.render_block(512, early.data());
    std::vector<int16_t> settle(12288 * 2, 0);
    glide.render_block(12288, settle.data());
    std::vector<int16_t> late(512 * 2, 0);
    glide.render_block(512, late.data());
    REQUIRE(glide.active_voice_count() == 1);
    REQUIRE(glide.active_voice_count(0, 48) == 1);
    REQUIRE(crossings(early) > crossings(late) * 1.5);

    // CC127 returns to poly mode for any controller value.
    glide.control_change(0, 127, 0);
    glide.all_sound_off();
    REQUIRE(glide.note_on(0, 48, 100));
    REQUIRE(glide.note_on(0, 60, 100));
    REQUIRE(glide.active_voice_count() == 2);

    // Mono note changes prefer the part's saved element slot only when it is
    // still free. With a two-element pool and equal initial ranks, selector 0
    // steals the highest element slot (channel 1 note 50 on element 1); the
    // next mono note releases/reuses channel 0's element instead of
    // reclaiming channel 1's active slot.
    sxg::Sgp2Engine reuse;
    reuse.configure(meta, wave, 44100, 2);
    reuse.control_change(0, 126, 1);  // mono on channel 0
    REQUIRE(reuse.note_on(0, 48, 100));  // element 0
    REQUIRE(reuse.note_on(1, 50, 100));  // element 1
    REQUIRE(reuse.note_on(1, 55, 100));  // pool full: steals element 1
    REQUIRE(reuse.active_voice_count(0, 48) == 1);
    REQUIRE(reuse.active_voice_count(1, 50) == 0);
    REQUIRE(reuse.active_voice_count(1, 55) == 1);
    REQUIRE(reuse.note_on(0, 60, 100));  // mono ch0 reuses saved element 0
    CHECK(reuse.active_voice_count(0, 60) == 1);
    CHECK(reuse.active_voice_count(1, 55) == 1);
    CHECK(reuse.active_voice_count(1, 50) == 0);

    // fix_broken_legato_porta gates mono legato retune-in-place (fixed)
    // versus the original/VST respawn of the target key's zone layers in the
    // shared mono slots. Render the G1-held / D5-staccato pattern in both
    // modes; fixed mode must retune the shared voice while broken mode
    // must reinitialize the slot, so their PCM must diverge.
    auto render_mono_pattern = [&](bool fix) {
        sxg::Sgp2Engine gate;
        gate.configure(meta, wave, 44100, 32);
        gate.set_fix_broken_legato_porta(fix);
        gate.control_change(0, 91, 0);
        gate.control_change(0, 93, 0);
        gate.control_change(0, 126, 127);
        gate.control_change(0, 65, 127);
        gate.control_change(0, 5, 32);
        REQUIRE(gate.note_on(0, 48, 100));
        std::vector<int16_t> out(2048 * 2, 0);
        std::vector<int16_t> block(4096 * 2, 0);
        gate.render_block(2048, out.data());
        REQUIRE(gate.active_voice_count(0, 48) == 1);
        REQUIRE(gate.note_on(0, 60, 100));
        REQUIRE(gate.active_voice_count(0, 60) == 1);
        gate.render_block(4096, block.data());
        out.insert(out.end(), block.begin(), block.end());
        gate.note_off(0, 60);
        REQUIRE(gate.active_voice_count(0, 48) == 1);
        gate.render_block(4096, block.data());
        out.insert(out.end(), block.begin(), block.end());
        gate.note_off(0, 48);
        REQUIRE(gate.note_on(0, 72, 100));
        REQUIRE(gate.active_voice_count(0, 72) == 1);
        gate.render_block(512, block.data());
        out.insert(out.end(), block.begin(), block.begin() + 512 * 2);
        return out;
    };
    const auto fixed = render_mono_pattern(true);
    const auto broken = render_mono_pattern(false);
    REQUIRE(fixed.size() == broken.size());
    long long pcm_diff = 0;
    for (size_t i = 0; i < fixed.size(); ++i) {
        const long long diff =
            static_cast<long long>(fixed[i]) - broken[i];
        pcm_diff += diff < 0 ? -diff : diff;
    }
    REQUIRE(pcm_diff > 1000);
    // Fixed held-key restore retunes the sounding mono voice in place: the
    // amplitude right after Note Off must continue the prior envelope/sample
    // instead of restarting the attack as the broken respawn path does.
    auto rms_range = [](const std::vector<int16_t>& pcm, size_t begin,
                        size_t frames) {
        double sum = 0.0;
        for (size_t i = begin; i < begin + frames * 2 && i < pcm.size(); ++i) {
            const double v = static_cast<double>(pcm[i]);
            sum += v * v;
        }
        return std::sqrt(sum / static_cast<double>(frames * 2));
    };
    const size_t note_off_pos = (2048 + 4096) * 2;
    const double pre_rms = rms_range(fixed, note_off_pos - 256 * 2, 256);
    const double post_rms = rms_range(fixed, note_off_pos, 32);
    REQUIRE(pre_rms > 100.0);
    CHECK(post_rms > pre_rms * 0.85);
}

TEST_CASE("SGP2 CC126/CC127 mono/poly ignore controller value") {
    auto bytes = make_metadata();
    auto le32_at = [&](size_t off) {
        return static_cast<uint32_t>(bytes[off]) |
               (static_cast<uint32_t>(bytes[off + 1]) << 8) |
               (static_cast<uint32_t>(bytes[off + 2]) << 16) |
               (static_cast<uint32_t>(bytes[off + 3]) << 24);
    };
    const size_t sample_off = le32_at(0x18 + 6 * 4);
    bytes[sample_off + 6] = 0x00;
    put_le32(bytes, sample_off + 16, 32);
    const auto meta = sxg::sgp2::Metadata::parse(bytes);
    std::vector<uint8_t> wave(128, 0);
    for (size_t f = 2; f < 36; ++f) {
        const double phase = 2.0 * 3.14159265358979323846 *
                             static_cast<double>((f - 2) % 32) / 32.0;
        const int16_t value =
            static_cast<int16_t>(12000.0 * std::sin(phase));
        wave[f * 2] = static_cast<uint8_t>(value & 0xFF);
        wave[f * 2 + 1] = static_cast<uint8_t>((value >> 8) & 0xFF);
    }
    sxg::Sgp2Engine engine;
    engine.configure(meta, wave, 44100, 32);
    engine.control_change(0, 91, 0);
    engine.control_change(0, 93, 0);

    // SGP2 sub_10026160 invokes the part hard-stop method (+12, the CC120
    // All Sound Off path) rather than the CC123 release path: Hold1 cannot
    // defer the flush and released tails are stopped too.
    engine.control_change(0, 64, 127);
    REQUIRE(engine.note_on(0, 48, 100));
    REQUIRE(engine.note_on(0, 60, 100));
    REQUIRE(engine.active_voice_count() == 2);
    engine.control_change(0, 126, 0);
    CHECK(engine.active_voice_count() == 0);
    engine.control_change(0, 64, 0);
    engine.all_sound_off();
    engine.control_change(0, 127, 1);
    REQUIRE(engine.note_on(0, 48, 100));
    engine.note_off(0, 48);
    REQUIRE(engine.active_voice_count() == 1);
    engine.control_change(0, 126, 0);
    CHECK(engine.active_voice_count() == 0);

    // Any CC126 value enables mono: the second note reuses the first slot.
    for (int value : {0, 1, 2, 64, 127}) {
        engine.all_sound_off();
        engine.control_change(0, 126, value);
        REQUIRE(engine.note_on(0, 48, 100));
        REQUIRE(engine.note_on(0, 60, 100));
        CHECK(engine.active_voice_count() == 1);
        CHECK(engine.active_voice_count(0, 60) == 1);
    }
    // Any CC127 value restores poly mode: both notes allocate voices.
    for (int value : {0, 1, 2, 64, 127}) {
        engine.all_sound_off();
        engine.control_change(0, 127, value);
        REQUIRE(engine.note_on(0, 48, 100));
        REQUIRE(engine.note_on(0, 60, 100));
        CHECK(engine.active_voice_count() == 2);
    }
    // With portamento active, the fixed legato path still honors CC126=0
    // and CC127=127 as mono/poly toggles.
    engine.all_sound_off();
    engine.control_change(0, 65, 127);
    engine.control_change(0, 5, 32);
    engine.control_change(0, 126, 0);
    REQUIRE(engine.note_on(0, 48, 100));
    REQUIRE(engine.note_on(0, 60, 100));
    CHECK(engine.active_voice_count() == 1);
    CHECK(engine.active_voice_count(0, 60) == 1);
    engine.all_sound_off();
    engine.control_change(0, 127, 127);
    REQUIRE(engine.note_on(0, 48, 100));
    REQUIRE(engine.note_on(0, 60, 100));
    CHECK(engine.active_voice_count() == 2);
    // Original/VST portamento bypass (fix_broken_legato_porta=false):
    // CC126=0 still sets mono mode, so gliding notes allocate like poly while
    // portamento is on, and mono slot reuse returns once CC65 is released.
    engine.all_sound_off();
    engine.set_fix_broken_legato_porta(false);
    engine.control_change(0, 65, 127);
    engine.control_change(0, 126, 0);
    REQUIRE(engine.note_on(0, 48, 100));
    REQUIRE(engine.note_on(0, 60, 100));
    CHECK(engine.active_voice_count() == 2);
    engine.all_sound_off();
    engine.control_change(0, 65, 0);
    REQUIRE(engine.note_on(0, 48, 100));
    REQUIRE(engine.note_on(0, 60, 100));
    CHECK(engine.active_voice_count() == 1);
}

TEST_CASE("SGP2 GS reset maps Bank Select to bank 119 and drums to 120") {
    auto bytes = make_fallback_metadata();
    auto le32_at = [&](size_t off) {
        return static_cast<uint32_t>(bytes[off]) |
               (static_cast<uint32_t>(bytes[off + 1]) << 8) |
               (static_cast<uint32_t>(bytes[off + 2]) << 16) |
               (static_cast<uint32_t>(bytes[off + 3]) << 24);
    };
    const size_t sec0 = le32_at(0x18 + 0 * 4);
    const size_t sec1 = le32_at(0x18 + 1 * 4);
    // GS variation rows live in bank 119 with LSB = GS bank MSB:
    // 119/0 row 0 (program 5 -> voice 1) and 119/16 row 6 (program 39 ->
    // voice 5). Existing bank 64/0 tests still use row 6 program 0.
    bytes[sec0 + 119u * 128u + 0u] = 0;
    bytes[sec0 + 119u * 128u + 16u] = 6;
    put_le16(bytes, sec1 + (6u * 128u + 39u) * 2u, 5);

    std::vector<uint8_t> wave(128, 0);
    for (size_t f = 2; f < 8; ++f) {
        const int16_t value = static_cast<int16_t>(12000 + 500 * f);
        wave[f * 2] = static_cast<uint8_t>(value & 0xFF);
        wave[f * 2 + 1] = static_cast<uint8_t>((value >> 8) & 0xFF);
    }
    const auto meta = sxg::sgp2::Metadata::parse(bytes);
    sxg::Sgp2Engine engine;
    engine.configure(meta, wave, 44100, 32);
    engine.sysex({0xF0, 0x41, 0x10, 0x42, 0x12, 0x40, 0x00,
                  0x7F, 0x00, 0x41, 0xF7});

    // GS Bank 16 / Program 39 selects bank 119 LSB 16 program 39 (voice 5,
    // key 55), not the melodic capital tone at key 50.
    engine.control_change(0, 0, 16);
    engine.control_change(0, 32, 0);
    engine.program_change(0, 39);
    REQUIRE(engine.note_on(0, 55, 100));
    engine.all_sound_off();
    REQUIRE_FALSE(engine.note_on(0, 50, 100));

    // GS Bank 5 is unassigned in bank 119, so it falls back to the saved
    // bank-119 LSB (16 misses program 5) and then bank 119 LSB 0 program 5
    // (voice 1, key 51).
    engine.control_change(0, 0, 5);
    engine.control_change(0, 32, 0);
    engine.program_change(0, 5);
    REQUIRE(engine.note_on(0, 51, 100));
    engine.all_sound_off();
    REQUIRE_FALSE(engine.note_on(0, 55, 100));

    // GS rhythm channel 10 ignores Bank Select and addresses bank 120/0;
    // program 25 is drum voice 11 (key 61), not bank 127's voice 9 (key 59).
    engine.control_change(9, 0, 127);
    engine.control_change(9, 32, 0);
    engine.program_change(9, 25);
    REQUIRE(engine.note_on(9, 61, 100));
    engine.all_sound_off();
    REQUIRE_FALSE(engine.note_on(9, 59, 100));
}

TEST_CASE("SGP2 looping drums release on Note Off and one-shots free slots") {
    auto bytes = make_metadata(true);
    auto le32_at = [&](size_t off) {
        return static_cast<uint32_t>(bytes[off]) |
               (static_cast<uint32_t>(bytes[off + 1]) << 8) |
               (static_cast<uint32_t>(bytes[off + 2]) << 16) |
               (static_cast<uint32_t>(bytes[off + 3]) << 24);
    };
    const size_t sample_off = le32_at(0x18 + 6 * 4);
    const size_t sec8 = le32_at(0x18 + 8 * 4);
    // Expand section 8 to 18 kits x 79 notes so kit 0 / note 60 can carry
    // the drum-setting Note Off receive bit (byte +9).
    bytes.resize(sec8 + 18u * 79u * 24u, 0);
    std::vector<uint8_t> wave(128, 0);
    for (size_t f = 2; f < 8; ++f) {
        const int16_t value = static_cast<int16_t>(6000 + 400 * f);
        wave[f * 2] = static_cast<uint8_t>(value & 0xFF);
        wave[f * 2 + 1] = static_cast<uint8_t>((value >> 8) & 0xFF);
    }

    auto activate_drum_note = [&](size_t kit, int note) {
        const size_t slot = sec8 +
            (kit * 79u + static_cast<size_t>(note - 13)) * 24u;
        bytes[slot + 0] = 64;
        bytes[slot + 1] = 64;
        bytes[slot + 2] = 127;
        bytes[slot + 4] = 64;
        bytes[slot + 5] = 127;
        bytes[slot + 6] = 127;
        bytes[slot + 10] = 1;
    };
    // A stored-loop drum with the Note Off receive flag set releases on
    // Note Off and retires the voice instead of looping forever.
    bytes[sample_off + 6] = 0x00;
    activate_drum_note(0, 60);
    bytes[sec8 + (0u * 79u + (60u - 13u)) * 24u + 9u] = 1;
    {
        const auto probe = sxg::sgp2::Metadata::parse(bytes);
        const uint32_t sub_off = probe.param_sub_block(0);
        if (sub_off != 0 && sub_off + 6 <= bytes.size()) {
            bytes[sub_off + 5] = 120;  // fast release rate index
        }
    }
    const auto loop_meta = sxg::sgp2::Metadata::parse(bytes);
    sxg::Sgp2Engine loop_engine;
    loop_engine.configure(loop_meta, wave, 44100, 32);
    loop_engine.control_change(9, 91, 0);
    loop_engine.control_change(9, 93, 0);
    loop_engine.control_change(9, 0, 127);
    loop_engine.control_change(9, 32, 0);
    loop_engine.program_change(9, 0);
    REQUIRE(loop_engine.note_on(9, 60, 100));
    std::vector<int16_t> pcm(256 * 2, 0);
    REQUIRE(loop_engine.render_block(256, pcm.data()));
    REQUIRE(loop_engine.active_voice_count() == 1);
    loop_engine.note_off(9, 60);
    std::vector<int16_t> release_pcm(4096 * 2, 0);
    REQUIRE(loop_engine.render_block(4096, release_pcm.data()));
    REQUIRE(loop_engine.active_voice_count() == 0);
    for (size_t i = release_pcm.size() - 128; i < release_pcm.size(); ++i) {
        REQUIRE(release_pcm[i] == 0);
    }

    // A one-shot percussion preset (Note Off receive clear, byte-6 bit 7
    // set) ignores Note Off while playing and frees its slot at sample end.
    bytes[sample_off + 6] = 0x80;
    bytes[sec8 + (0u * 79u + (60u - 13u)) * 24u + 9u] = 0;
    const auto oneshot_meta = sxg::sgp2::Metadata::parse(bytes);
    sxg::Sgp2Engine oneshot_engine;
    oneshot_engine.configure(oneshot_meta, wave, 44100, 32);
    oneshot_engine.control_change(9, 91, 0);
    oneshot_engine.control_change(9, 93, 0);
    oneshot_engine.control_change(9, 0, 127);
    oneshot_engine.control_change(9, 32, 0);
    oneshot_engine.program_change(9, 0);
    REQUIRE(oneshot_engine.note_on(9, 60, 100));
    oneshot_engine.note_off(9, 60);
    std::vector<int16_t> oneshot_pcm(256 * 2, 0);
    REQUIRE(oneshot_engine.render_block(256, oneshot_pcm.data()));
    bool audible = false;
    for (int16_t v : oneshot_pcm) {
        if (v != 0) {
            audible = true;
            break;
        }
    }
    REQUIRE(audible);
    REQUIRE(oneshot_engine.active_voice_count() == 0);

    // A looping open-hat-style preset with Note Off receive clear ignores
    // Note Off (the preset envelope/choke group controls it instead).
    bytes[sample_off + 6] = 0x00;
    const auto choke_meta = sxg::sgp2::Metadata::parse(bytes);
    sxg::Sgp2Engine choke_engine;
    choke_engine.configure(choke_meta, wave, 44100, 32);
    choke_engine.control_change(9, 91, 0);
    choke_engine.control_change(9, 93, 0);
    choke_engine.control_change(9, 0, 127);
    choke_engine.control_change(9, 32, 0);
    choke_engine.program_change(9, 0);
    REQUIRE(choke_engine.note_on(9, 60, 100));
    choke_engine.note_off(9, 60);
    std::vector<int16_t> choke_pcm(256 * 2, 0);
    REQUIRE(choke_engine.render_block(256, choke_pcm.data()));
    REQUIRE(choke_engine.active_voice_count() == 1);
}

TEST_CASE("SGP2 steals low-priority released and one-shot-off voices first") {
    auto bytes = make_metadata(true);
    auto le32_at = [&](size_t off) {
        return static_cast<uint32_t>(bytes[off]) |
               (static_cast<uint32_t>(bytes[off + 1]) << 8) |
               (static_cast<uint32_t>(bytes[off + 2]) << 16) |
               (static_cast<uint32_t>(bytes[off + 3]) << 24);
    };
    const size_t sample_off = le32_at(0x18 + 6 * 4);
    std::vector<uint8_t> wave(128, 0);
    for (size_t f = 2; f < 8; ++f) {
        const int16_t value = static_cast<int16_t>(7000 + 500 * f);
        wave[f * 2] = static_cast<uint8_t>(value & 0xFF);
        wave[f * 2 + 1] = static_cast<uint8_t>((value >> 8) & 0xFF);
    }
    auto configure = [&](sxg::Sgp2Engine& engine) {
        const auto meta = sxg::sgp2::Metadata::parse(bytes);
        engine.configure(meta, wave, 44100, 2);
        engine.control_change(9, 91, 0);
        engine.control_change(9, 93, 0);
        engine.program_change(9, 0);
    };

    // With no released voices and equal ranks, selector 0 steals the highest
    // element slot (the second note on element 1).
    bytes[sample_off + 6] = 0x80;  // one-shot
    sxg::Sgp2Engine oldest_engine;
    configure(oldest_engine);
    REQUIRE(oldest_engine.note_on(9, 60, 100));
    REQUIRE(oldest_engine.note_on(9, 61, 100));
    REQUIRE(oldest_engine.note_on(9, 62, 100));
    CHECK(oldest_engine.active_voice_count(9, 60) == 1);
    CHECK(oldest_engine.active_voice_count(9, 61) == 0);
    CHECK(oldest_engine.active_voice_count(9, 62) == 1);

    // A keyed-off one-shot keeps its slot low priority and is stolen before
    // the older held voice.
    sxg::Sgp2Engine oneshot_engine;
    configure(oneshot_engine);
    REQUIRE(oneshot_engine.note_on(9, 60, 100));
    REQUIRE(oneshot_engine.note_on(9, 61, 100));
    oneshot_engine.note_off(9, 61);
    REQUIRE(oneshot_engine.note_on(9, 62, 100));
    CHECK(oneshot_engine.active_voice_count(9, 60) == 1);
    CHECK(oneshot_engine.active_voice_count(9, 61) == 0);
    CHECK(oneshot_engine.active_voice_count(9, 62) == 1);

    // A stored-loop release tail is equally low priority.
    bytes[sample_off + 6] = 0x00;  // stored loop
    sxg::Sgp2Engine release_engine;
    configure(release_engine);
    REQUIRE(release_engine.note_on(9, 60, 100));
    REQUIRE(release_engine.note_on(9, 61, 100));
    release_engine.note_off(9, 61);
    REQUIRE(release_engine.note_on(9, 62, 100));
    CHECK(release_engine.active_voice_count(9, 60) == 1);
    CHECK(release_engine.active_voice_count(9, 61) == 0);
    CHECK(release_engine.active_voice_count(9, 62) == 1);
}

TEST_CASE("SGP2 element pool prefers released elements on a rank tie") {
    const auto meta = sxg::sgp2::Metadata::parse(make_looping_metadata());
    const auto wave = make_loop_wave();
    sxg::Sgp2Engine engine;
    engine.configure(meta, wave, 44100, 3);
    REQUIRE(engine.note_on(0, 60, 100));  // element 0
    REQUIRE(engine.note_on(0, 62, 100));  // element 1
    REQUIRE(engine.note_on(0, 64, 100));  // element 2
    engine.note_off(0, 62);               // element 1 payload flags bit 7
    // Selector 8 considers only released elements (flags bit 7 set, bit 3
    // clear) and keeps the lowest element slot on an equal rank, so the
    // release tail of note 62 is stolen instead of held note 64 (element 2).
    REQUIRE(engine.note_on(0, 65, 100));
    CHECK(engine.active_voice_count(0, 60) == 1);
    CHECK(engine.active_voice_count(0, 62) == 0);
    CHECK(engine.active_voice_count(0, 64) == 1);
    CHECK(engine.active_voice_count(0, 65) == 1);
}

TEST_CASE("SGP2 drum alt groups choke hi-hat open/closed/pedal voices") {
    auto bytes = make_metadata(true);
    auto le32_at = [&](size_t off) {
        return static_cast<uint32_t>(bytes[off]) |
               (static_cast<uint32_t>(bytes[off + 1]) << 8) |
               (static_cast<uint32_t>(bytes[off + 2]) << 16) |
               (static_cast<uint32_t>(bytes[off + 3]) << 24);
    };
    const size_t sec8 = le32_at(0x18 + 8 * 4);
    const size_t voice1 = le32_at(le32_at(0x18 + 2 * 4) + 4);
    const size_t sample_off = le32_at(0x18 + 6 * 4);
    // Expand section 8 to 18 kits x 79 notes (notes 13..91).
    bytes.resize(sec8 + 18u * 79u * 24u, 0);
    bytes[voice1 + 6] = 1;  // voice header kit row
    bytes[sample_off + 6] = 0x00;  // stored loop so voices stay active
    auto activate_drum_note = [&](int note) {
        const size_t slot = sec8 +
            (1u * 79u + static_cast<size_t>(note - 13)) * 24u;
        bytes[slot + 0] = 64;
        bytes[slot + 1] = 64;
        bytes[slot + 2] = 127;
        bytes[slot + 4] = 64;
        bytes[slot + 5] = 127;
        bytes[slot + 6] = 127;
        bytes[slot + 10] = 1;
    };
    auto set_alt_group = [&](int note, uint8_t group) {
        activate_drum_note(note);
        const size_t slot = sec8 +
            (1u * 79u + static_cast<size_t>(note - 13)) * 24u;
        bytes[slot + 3] = group;
    };
    set_alt_group(42, 1);
    set_alt_group(44, 1);
    set_alt_group(46, 1);
    set_alt_group(45, 0);

    const auto meta = sxg::sgp2::Metadata::parse(bytes);
    std::vector<uint8_t> wave(128, 0);
    for (size_t f = 2; f < 8; ++f) {
        const int16_t value = static_cast<int16_t>(7000 + 500 * f);
        wave[f * 2] = static_cast<uint8_t>(value & 0xFF);
        wave[f * 2 + 1] = static_cast<uint8_t>((value >> 8) & 0xFF);
    }
    sxg::Sgp2Engine engine;
    engine.configure(meta, wave, 44100, 32);
    engine.control_change(9, 91, 0);
    engine.control_change(9, 93, 0);
    engine.program_change(9, 0);
    auto trigger = [&](int note) {
        REQUIRE(engine.note_on(9, note, 100));
        std::vector<int16_t> pcm(64 * 2, 0);
        engine.render_block(64, pcm.data());
    };
    trigger(42);
    REQUIRE(engine.active_voice_count() == 1);
    trigger(44);
    REQUIRE(engine.active_voice_count() == 1);
    trigger(46);
    REQUIRE(engine.active_voice_count() == 1);
    trigger(42);
    REQUIRE(engine.active_voice_count() == 1);
    // A drum note with alt group 0 does not choke another group voice.
    engine.control_change(9, 0, 127);
    engine.program_change(9, 0);
    trigger(45);
    REQUIRE(engine.active_voice_count() == 2);
}

TEST_CASE("SGP2 capital-tone fallback follows reference rules") {
    const auto meta = sxg::sgp2::Metadata::parse(make_fallback_metadata());
    std::vector<uint8_t> wave(128, 0);
    for (size_t f = 2; f < 8; ++f) {
        const int16_t value = static_cast<int16_t>(12000 + 500 * f);
        wave[f * 2] = static_cast<uint8_t>(value & 0xFF);
        wave[f * 2 + 1] = static_cast<uint8_t>((value >> 8) & 0xFF);
    }
    sxg::Sgp2Engine engine;
    engine.configure(meta, wave, 44100, 32);
    auto can_play = [&](int channel, int key) {
        engine.all_sound_off();
        const bool started = engine.note_on(channel, key, 100);
        engine.all_sound_off();
        return started;
    };
    auto set_patch = [&](int channel, int msb, int lsb, int program) {
        engine.control_change(channel, 0, msb);
        engine.control_change(channel, 32, lsb);
        engine.program_change(channel, program);
    };
    auto expect_silent = [&](int channel) {
        for (int key = 50; key <= 63; ++key) {
            REQUIRE_FALSE(can_play(channel, key));
        }
    };

    // Default bank 0/0 program 0.
    REQUIRE(can_play(0, 50));

    // Bank 0/1 program 6 is a variation tone. An unassigned LSB row uses the
    // last resolved LSB for bank 0, while a missing program in an assigned
    // row falls back to bank 0/0 program 8.
    set_patch(0, 0, 1, 6);
    REQUIRE(can_play(0, 55));
    set_patch(0, 0, 2, 6);
    REQUIRE(can_play(0, 55));
    set_patch(0, 0, 1, 8);
    REQUIRE(can_play(0, 53));
    set_patch(0, 0, 2, 6);
    REQUIRE(can_play(0, 55));
    set_patch(0, 0, 2, 8);
    REQUIRE(can_play(0, 53));

    // GM2 bank 121 missing variation rows/programs resolve to LSB 0.
    set_patch(0, 121, 1, 5);
    REQUIRE(can_play(0, 57));
    set_patch(0, 121, 9, 5);
    REQUIRE(can_play(0, 56));

    // Bank select alone stays pending until a program change commits it.
    set_patch(0, 0, 1, 6);
    REQUIRE(can_play(0, 55));
    engine.control_change(0, 0, 8);
    engine.control_change(0, 32, 0);
    REQUIRE(can_play(0, 55));

    // Unsupported banks and missing SFX programs silence the part instead of
    // retaining the previous voice.
    set_patch(0, 8, 0, 5);
    expect_silent(0);
    set_patch(0, 64, 0, 0);
    REQUIRE(can_play(0, 62));
    set_patch(0, 64, 0, 2);
    expect_silent(0);
    set_patch(0, 126, 0, 0);
    REQUIRE(can_play(0, 63));
    set_patch(0, 126, 0, 5);
    expect_silent(0);

    // Drum banks ignore LSB and retain their own previous valid program:
    // PC26 (MIDI 25) -> PC27 (MIDI 26) stays on the PC26 kit, while switching
    // into another drum bank uses that bank's own saved kit.
    set_patch(0, 127, 0, 0);
    REQUIRE(can_play(0, 58));
    set_patch(0, 127, 0, 25);
    REQUIRE(can_play(0, 59));
    set_patch(0, 127, 0, 26);
    REQUIRE(can_play(0, 59));
    set_patch(0, 127, 1, 25);
    REQUIRE(can_play(0, 59));
    set_patch(0, 120, 0, 26);
    REQUIRE(can_play(0, 60));
    set_patch(0, 120, 0, 25);
    REQUIRE(can_play(0, 61));
    set_patch(0, 120, 0, 26);
    REQUIRE(can_play(0, 61));
    set_patch(0, 127, 0, 26);
    REQUIRE(can_play(0, 59));

    // Default channel 10 drum bank uses the same capital fallback rules.
    sxg::Sgp2Engine channel10;
    channel10.configure(meta, wave, 44100, 32);
    REQUIRE(channel10.note_on(9, 58, 100));
    channel10.all_sound_off();
    channel10.program_change(9, 25);
    REQUIRE(channel10.note_on(9, 59, 100));
    channel10.all_sound_off();
    channel10.program_change(9, 26);
    REQUIRE(channel10.note_on(9, 59, 100));
}

TEST_CASE("SGP2 XG SysEx program selection is authoritative") {
    const auto meta = sxg::sgp2::Metadata::parse(make_fallback_metadata());
    std::vector<uint8_t> wave(128, 0);
    for (size_t f = 2; f < 8; ++f) {
        const int16_t value = static_cast<int16_t>(12000 + 500 * f);
        wave[f * 2] = static_cast<uint8_t>(value & 0xFF);
        wave[f * 2 + 1] = static_cast<uint8_t>((value >> 8) & 0xFF);
    }
    sxg::Sgp2Engine engine;
    engine.configure(meta, wave, 44100, 32);
    auto xg_part = [](uint8_t part, uint8_t low, uint8_t value) {
        return std::vector<uint8_t>{0xF0, 0x43, 0x10, 0x4C, 0x08,
                                    part, low, value, 0xF7};
    };
    auto can_play = [&](int key) {
        engine.all_sound_off();
        const bool started = engine.note_on(0, key, 100);
        engine.all_sound_off();
        return started;
    };

    // Receive Bank Select off; XG SysEx still selects bank 0/1 program 6
    // (voice with zone key 55).
    engine.sysex(xg_part(0, 0x40, 0));
    engine.sysex(xg_part(0, 0x01, 0));
    engine.sysex(xg_part(0, 0x02, 1));
    engine.sysex(xg_part(0, 0x03, 6));
    REQUIRE(can_play(55));
    REQUIRE_FALSE(can_play(52));

    // Frontend note-on bank arguments are stale (0/0) but must not replace
    // the SysEx-selected pending bank.
    engine.all_sound_off();
    REQUIRE(engine.note_on(0, 55, 100, 0, 0, 0));
    engine.all_sound_off();
    engine.program_change(0, 5);
    REQUIRE(can_play(54));   // bank 0/1 program 5
    REQUIRE_FALSE(can_play(51));  // bank 0/0 program 5 would be key 51

    // Re-enabling Bank Select lets CC0/32 take over again.
    engine.sysex(xg_part(0, 0x40, 1));
    engine.control_change(0, 0, 0);
    engine.control_change(0, 32, 0);
    engine.program_change(0, 6);
    REQUIRE(can_play(52));
    REQUIRE_FALSE(can_play(55));

    // Channel 10 default-drum normalization applies to Bank Select, not XG
    // SysEx part bank/program selection.
    engine.sysex(xg_part(9, 0x01, 0));
    engine.sysex(xg_part(9, 0x02, 1));
    engine.sysex(xg_part(9, 0x03, 6));
    engine.all_sound_off();
    REQUIRE(engine.note_on(9, 55, 100));
    engine.all_sound_off();
    REQUIRE_FALSE(engine.note_on(9, 58, 100));
}

TEST_CASE("SGP2 drum pitch centers at key 60 and applies parameter base tuning") {
    // Bank 127/0 drum voice: sample root 46 (A#2), sample coarse -24
    // semitones, fine +4; parameter base-block coarse +4 semitones. The
    // reference pitch at key 46 is:
    //   (-24*100 + 25*4/32) + 4*100 + 100*(60 - 46) = -597 cents.
    auto bytes = make_metadata(true);
    const uint32_t sec0 = 0x40;
    const uint32_t sec1 = sec0 + 0x4000;
    const uint32_t sec2 = sec1 + 0x5700;
    const uint32_t voice0_off = sec2 + 2 * 4;
    const uint32_t sec3 = voice0_off + 2 * 44;
    const uint32_t table3 = sec3;
    const uint32_t param_off = table3 + 4;
    const uint32_t sec4 = param_off + 20;
    const uint32_t sec6 = sec4 + 4 * 128 + 128;
    const uint32_t sample = sec6;
    bytes[sample + 0] = 46;    // root key
    bytes[sample + 1] = 0x68;  // signed-7-bit -24 semitones
    bytes[sample + 2] = 0x04;  // fine +4
    bytes[sample + 6] = 0x80;  // one-shot
    put_le32(bytes, sample + 8, 1024);   // anchor = frame 1024
    put_le32(bytes, sample + 12, 1024);  // attack = 1024 frames
    put_le32(bytes, sample + 16, 1024);  // body = 1024 frames
    // Base block begins at param_off + 28; its coarse byte is +26.
    bytes[param_off + 28 + 26] = 4;

    const auto meta = sxg::sgp2::Metadata::parse(bytes);
    std::vector<uint8_t> wave(3072 * 2, 0);
    for (size_t f = 0; f < 3072; ++f) {
        const double v = 10000.0 * std::sin(
            2.0 * 3.14159265358979323846 * static_cast<double>(f) / 64.0);
        const int16_t s = static_cast<int16_t>(v);
        wave[f * 2] = static_cast<uint8_t>(static_cast<uint16_t>(s) & 0xFF);
        wave[f * 2 + 1] =
            static_cast<uint8_t>(static_cast<uint16_t>(s) >> 8);
    }

    sxg::Sgp2Engine engine;
    engine.configure(meta, wave, 44100, 32);
    engine.control_change(9, 91, 0);
    engine.control_change(9, 93, 0);
    engine.control_change(9, 0, 127);
    engine.control_change(9, 32, 0);
    engine.program_change(9, 0);
    REQUIRE(engine.note_on(9, 46, 100));
    std::vector<int16_t> pcm(4096 * 2, 0);
    REQUIRE(engine.render_block(4096, pcm.data()));

    std::vector<double> mono(pcm.size() / 2);
    for (size_t i = 0; i < mono.size(); ++i) {
        mono[i] = 0.5 * (static_cast<double>(pcm[i * 2]) +
                         static_cast<double>(pcm[i * 2 + 1]));
    }
    size_t onset = 0;
    while (onset < mono.size() && std::abs(mono[onset]) < 500.0) ++onset;
    REQUIRE(onset + 2600 < mono.size());
    size_t first_cross = 0, last_cross = 0;
    int crossings = 0;
    double previous = mono[onset + 200];
    for (size_t i = onset + 201; i < onset + 2400; ++i) {
        const double current = mono[i];
        if (previous < 0.0 && current >= 0.0) {
            const double frac = -previous / (current - previous);
            const double t = static_cast<double>(i - 1) + frac;
            if (crossings == 0) first_cross = static_cast<size_t>(t);
            last_cross = static_cast<size_t>(t);
            ++crossings;
        }
        previous = current;
    }
    REQUIRE(crossings >= 8);
    const double measured_hz =
        static_cast<double>(crossings - 1) * 44100.0 /
        static_cast<double>(last_cross - first_cross);
    const double sample_hz = 44100.0 / 64.0;
    const double expected_hz =
        sample_hz * std::pow(2.0, -597.0 / 1200.0);
    CHECK(std::abs(measured_hz - expected_hz) < expected_hz * 0.03);
}

TEST_CASE("SGP2 part level curve follows the reference volume/expression table") {
    const auto meta = sxg::sgp2::Metadata::parse(make_metadata());
    std::vector<uint8_t> wave(64, 0);
    for (size_t f = 2; f < 8; ++f) {
        const int16_t v = 12000;
        wave[f * 2] = static_cast<uint8_t>(v & 0xFF);
        wave[f * 2 + 1] = static_cast<uint8_t>((v >> 8) & 0xFF);
    }
    auto render = [&](int volume, int expression) {
        sxg::Sgp2Engine engine;
        engine.configure(meta, wave, 44100, 32);
        engine.control_change(0, 91, 0);
        engine.control_change(0, 93, 0);
        engine.control_change(0, 7, volume);
        engine.control_change(0, 11, expression);
        REQUIRE(engine.note_on(0, 60, 100));
        std::vector<int16_t> pcm(64 * 2, 0);
        engine.render_block(64, pcm.data());
        int peak = 0;
        for (int16_t v : pcm) peak = std::max(peak, std::abs(static_cast<int>(v)));
        return peak;
    };
    // The reference table folds CC7=100/CC11=127 to level 11 and
    // CC7=127/CC11=127 to level 0; at level 32 the attenuation table is 0
    // while at 43 it is 8 (part curve == table entry difference).
    const int p100 = render(100, 127);
    const int p127 = render(127, 127);
    const int p32 = render(32, 127);
    REQUIRE(p100 > 0);
    REQUIRE(p127 > p100);
    REQUIRE(p100 > p32);
    // Exact reference curve values: attenuation table[200] = 11,
    // table[255] = 0, table[64] = 64.
    REQUIRE(sxg::sgp2::kSgp2PartGainAttenuation[200] == 11);
    REQUIRE(sxg::sgp2::kSgp2PartGainAttenuation[255] == 0);
    REQUIRE(sxg::sgp2::kSgp2PartGainAttenuation[64] == 64);
}

TEST_CASE("SGP2 XG Effect1 type edits disable and reset the effect chains") {
    const auto meta = sxg::sgp2::Metadata::parse(make_metadata());
    std::vector<uint8_t> wave(128, 0);
    for (size_t f = 2; f < 8; ++f) {
        const int16_t v = 9000;
        wave[f * 2] = static_cast<uint8_t>(v & 0xFF);
        wave[f * 2 + 1] = static_cast<uint8_t>((v >> 8) & 0xFF);
    }
    auto first_sample = [&](sxg::Sgp2Engine& engine) {
        REQUIRE(engine.note_on(0, 60, 100));
        std::vector<int16_t> pcm(64 * 2, 0);
        engine.render_block(64, pcm.data());
        for (int16_t v : pcm) {
            if (v != 0) return static_cast<int>(v);
        }
        return 0;
    };
    sxg::Sgp2Engine engine;
    engine.configure(meta, wave, 44100, 32);
    engine.control_change(0, 91, 0);
    engine.control_change(0, 93, 0);
    const int default_first = first_sample(engine);
    engine.all_sound_off();
    // Effect2 (chorus) type MSB/LSB at 02 01 20/21 -> 0 disables the chain
    // (sub_1002CF90 maps 0x41/0 -> algorithm 1 and 0/0 -> 0).
    engine.sysex({0xF0, 0x43, 0x10, 0x4C, 0x02, 0x01, 0x20, 0x00, 0xF7});
    engine.sysex({0xF0, 0x43, 0x10, 0x4C, 0x02, 0x01, 0x21, 0x00, 0xF7});
    const int disabled_first = first_sample(engine);
    engine.all_sound_off();
    // XG System On resets Effect1 to the reference default table (type 1).
    engine.sysex({0xF0, 0x43, 0x10, 0x4C, 0x00, 0x00, 0x7E, 0x00, 0xF7});
    const int reset_first = first_sample(engine);
    REQUIRE(default_first != 0);
    REQUIRE(disabled_first == default_first);
    REQUIRE(reset_first == default_first);
}

TEST_CASE("SGP2 XG Effect1 reverb and chorus algorithms render distinctly") {
    const auto meta = sxg::sgp2::Metadata::parse(make_metadata());
    std::vector<uint8_t> wave(512, 0);
    for (size_t f = 2; f < 64; ++f) {
        const int16_t v = static_cast<int16_t>(9000.0 * std::sin(
            static_cast<double>(f) * 0.05));
        wave[f * 2] = static_cast<uint8_t>(v & 0xFF);
        wave[f * 2 + 1] = static_cast<uint8_t>((v >> 8) & 0xFF);
    }
    auto render = [&](std::initializer_list<std::vector<uint8_t>> edits,
                      int cc_reverb, int cc_chorus) {
        sxg::Sgp2Engine engine;
        engine.configure(meta, wave, 44100, 32);
        engine.control_change(0, 91, 0);
        engine.control_change(0, 93, 0);
        for (const auto& e : edits) engine.sysex(e);
        engine.control_change(0, 91, cc_reverb);
        engine.control_change(0, 93, cc_chorus);
        // Let the reference send-coefficient ramp reach its target so the
        // short synthetic note is processed by the effect chain.
        std::vector<int16_t> pre_roll(32768 * 2, 0);
        engine.render_block(32768, pre_roll.data());
        REQUIRE(engine.note_on(0, 60, 100));
        std::vector<int16_t> pcm(16384 * 2, 0);
        engine.render_block(16384, pcm.data());
        double sum = 0.0;
        for (int16_t v : pcm) sum += static_cast<double>(v) * v;
        const double rms = std::sqrt(sum / static_cast<double>(pcm.size()));
        return std::make_pair(rms, pcm);
    };
    auto energy_diff = [](const std::vector<int16_t>& a,
                          const std::vector<int16_t>& b) {
        double sum = 0.0;
        for (size_t i = 0; i < a.size(); ++i) {
            const double d = static_cast<double>(a[i]) - b[i];
            sum += d * d;
        }
        return std::sqrt(sum / static_cast<double>(a.size()));
    };
    const std::vector<uint8_t> rev_type1 = {0xF0, 0x43, 0x10, 0x4C,
                                            0x02, 0x01, 0x00, 0x01, 0x00, 0xF7};
    const std::vector<uint8_t> rev_type4 = {0xF0, 0x43, 0x10, 0x4C,
                                            0x02, 0x01, 0x00, 0x04, 0x00, 0xF7};
    const std::vector<uint8_t> rev_param3_change = {
        0xF0, 0x43, 0x10, 0x4C, 0x02, 0x01, 0x05, 0x40, 0xF7};
    const std::vector<uint8_t> rev_return_zero = {
        0xF0, 0x43, 0x10, 0x4C, 0x02, 0x01, 0x0C, 0x00, 0xF7};
    const auto rev1 = render({rev_type1}, 127, 0);
    const auto rev4 = render({rev_type4}, 127, 0);
    const auto rev1_edit = render({rev_type1, rev_param3_change}, 127, 0);
    const auto rev1_return0 = render({rev_type1, rev_return_zero}, 127, 0);
    REQUIRE(rev1.first > 0.0);
    REQUIRE(rev4.first > 0.0);
    REQUIRE(energy_diff(rev1.second, rev4.second) > 10.0);
    REQUIRE(rev1_edit.first > 0.0);
    REQUIRE(energy_diff(rev1.second, rev1_edit.second) > 1.0);
    REQUIRE(rev1_return0.first > 0.0);
    REQUIRE(energy_diff(rev1.second, rev1_return0.second) > 1.0);

    const std::vector<uint8_t> cho_type1 = {0xF0, 0x43, 0x10, 0x4C,
                                            0x02, 0x01, 0x20, 0x42, 0x00, 0xF7};
    const std::vector<uint8_t> cho_type2 = {0xF0, 0x43, 0x10, 0x4C,
                                            0x02, 0x01, 0x20, 0x42, 0x01, 0xF7};
    const std::vector<uint8_t> cho_type3 = {0xF0, 0x43, 0x10, 0x4C,
                                            0x02, 0x01, 0x20, 0x43, 0x01, 0xF7};
    const std::vector<uint8_t> cho_param2_change = {
        0xF0, 0x43, 0x10, 0x4C, 0x02, 0x01, 0x24, 0x00, 0xF7};
    const std::vector<uint8_t> cho_pan_zero = {
        0xF0, 0x43, 0x10, 0x4C, 0x02, 0x01, 0x2D, 0x00, 0xF7};
    const auto cho1 = render({cho_type1}, 0, 127);
    const auto cho2 = render({cho_type2}, 0, 127);
    const auto cho3 = render({cho_type3}, 0, 127);
    const auto cho1_edit = render({cho_type1, cho_param2_change}, 0, 127);
    const auto cho1_pan0 = render({cho_type1, cho_pan_zero}, 0, 127);
    REQUIRE(cho1.first > 0.0);
    REQUIRE(cho2.first > 0.0);
    REQUIRE(cho3.first > 0.0);
    REQUIRE(energy_diff(cho1.second, cho2.second) > 10.0);
    REQUIRE(energy_diff(cho2.second, cho3.second) > 10.0);
    REQUIRE(energy_diff(cho1.second, cho1_edit.second) > 1.0);
    REQUIRE(cho1_pan0.first > 0.0);
    REQUIRE(energy_diff(cho1.second, cho1_pan0.second) > 1.0);
}

TEST_CASE("SGP2 velocity sense uses SGP2 fixed-point depth and offset") {
    auto base_bytes = make_metadata();
    auto le32_at = [&](size_t off) {
        return static_cast<uint32_t>(base_bytes[off]) |
               (static_cast<uint32_t>(base_bytes[off + 1]) << 8) |
               (static_cast<uint32_t>(base_bytes[off + 2]) << 16) |
               (static_cast<uint32_t>(base_bytes[off + 3]) << 24);
    };
    const uint32_t table2 = le32_at(0x18 + 2 * 4);
    const uint32_t voice0_off = le32_at(table2);
    const uint32_t zone = voice0_off + 16 + 12;
    const uint32_t sample_off = le32_at(0x18 + 6 * 4);
    std::vector<uint8_t> wave(128, 0);
    for (size_t f = 2; f < 36; ++f) {
        const double phase = 2.0 * 3.14159265358979323846 *
                             static_cast<double>((f - 2) % 32) / 32.0;
        const int16_t value =
            static_cast<int16_t>(12000.0 * std::sin(phase));
        wave[f * 2] = static_cast<uint8_t>(value & 0xFF);
        wave[f * 2 + 1] = static_cast<uint8_t>((value >> 8) & 0xFF);
    }
    auto render_note = [&](int depth, int offset, int velocity,
                           bool apply_sense, int zone_vel_high) {
        auto bytes = base_bytes;
        bytes[zone + 2] = static_cast<uint8_t>(zone_vel_high);
        bytes[sample_off + 6] = 0x00;  // loop so the probe sustains
        const auto meta = sxg::sgp2::Metadata::parse(bytes);
        sxg::Sgp2Engine engine;
        engine.configure(meta, wave, 44100, 32);
        engine.control_change(0, 91, 0);
        engine.control_change(0, 93, 0);
        if (apply_sense) {
            engine.sysex({0xF0, 0x43, 0x10, 0x4C, 0x08, 0, 0x0C,
                          static_cast<uint8_t>(depth), 0xF7});
            engine.sysex({0xF0, 0x43, 0x10, 0x4C, 0x08, 0, 0x0D,
                          static_cast<uint8_t>(offset), 0xF7});
        }
        const bool started = engine.note_on(0, 60, velocity);
        std::vector<int16_t> pcm(1024 * 2, 0);
        if (started) {
            engine.render_block(1024, pcm.data());
        }
        return std::make_pair(started, pcm);
    };

    // depth=64, offset=25, velocity=85 -> (85*64)>>6 + 2*25 - 127 = 8.
    const auto sensed8 = render_note(64, 25, 85, true, 8);
    const auto direct8 = render_note(64, 25, 8, false, 8);
    REQUIRE(sensed8.first);
    REQUIRE(direct8.first);
    REQUIRE(std::any_of(sensed8.second.begin(), sensed8.second.end(),
                        [](int16_t v) { return v != 0; }));
    REQUIRE(sensed8.second == direct8.second);

    // depth=127, offset=25, velocity=85 -> 168 + 50 - 127 = 91.
    const auto sensed91 = render_note(127, 25, 85, true, 91);
    const auto direct91 = render_note(127, 25, 91, false, 91);
    REQUIRE(sensed91.first);
    REQUIRE(direct91.first);
    REQUIRE(sensed91.second == direct91.second);

    // depth=0, offset=64 clamps result 1 to the reference minimum 2.
    const auto sensed2 = render_note(0, 64, 85, true, 2);
    const auto direct2 = render_note(0, 64, 2, false, 2);
    REQUIRE(sensed2.first);
    REQUIRE(direct2.first);
    REQUIRE(sensed2.second == direct2.second);
}

TEST_CASE("SGP2 Universal 09/01 and 09/03 apply all pairs and 09/02 is a no-op") {
    const auto meta = sxg::sgp2::Metadata::parse(make_looping_metadata());
    const auto wave = make_loop_wave();
    auto render = [&](const std::vector<std::vector<uint8_t>>& messages,
                      int pressure, int ac2) {
        sxg::Sgp2Engine engine;
        engine.configure(meta, wave, 44100, 32);
        engine.control_change(0, 91, 0);
        engine.control_change(0, 93, 0);
        for (const auto& message : messages) engine.sysex(message);
        REQUIRE(engine.note_on(0, 60, 100));
        engine.channel_pressure(0, pressure);
        engine.control_change(0, 0x50, ac2);
        std::vector<int16_t> pcm(512 * 2, 0);
        REQUIRE(engine.render_block(512, pcm.data()));
        return pcm;
    };
    // 09/01 pair 0 = 64 is neutral; pair 2 = 127 maps channel pressure to
    // amplitude. Only the multi-pair form should make pressure 127 differ
    // from pressure 0 (and from the single-pair form).
    const std::vector<uint8_t> pair_neutral = {
        0xF0, 0x7F, 0x7F, 0x09, 0x01, 0x00, 0x00, 0x40, 0xF7};
    const std::vector<uint8_t> multi_amp = {
        0xF0, 0x7F, 0x7F, 0x09, 0x01, 0x00,
        0x00, 0x40, 0x02, 0x7F, 0xF7};
    const auto single0 = render({pair_neutral}, 0, 0);
    const auto multi0 = render({multi_amp}, 0, 0);
    const auto multi127 = render({multi_amp}, 127, 0);
    REQUIRE(multi127 != multi0);
    REQUIRE(multi127 != single0);

    // 09/02 poly-pressure destination setting is an explicit no-op; it must
    // not reset or alter the 09/01 channel-pressure amp matrix.
    const auto no_0902 = render({multi_amp}, 127, 0);
    const auto with_0902 = render(
        {multi_amp, {0xF0, 0x7F, 0x7F, 0x09, 0x02, 0x00, 0x02, 0x00, 0xF7}},
        127, 0);
    REQUIRE(no_0902 == with_0902);

    // 09/03 assigns AC2 controller 80 (0x50); pair 2 = 127 maps CC80 to
    // amplitude, so CC80=127 must differ from CC80=0.
    const std::vector<uint8_t> cc_multi = {
        0xF0, 0x7F, 0x7F, 0x09, 0x03, 0x00, 0x50,
        0x03, 0x00, 0x02, 0x7F, 0xF7};
    const auto cc0 = render({cc_multi}, 0, 0);
    const auto cc127 = render({cc_multi}, 0, 127);
    REQUIRE(cc127 != cc0);
}

TEST_CASE("SGP2 Universal 0A/01 applies every key-based pair") {
    auto bytes = make_metadata(true);
    const auto le32 = [&](size_t off) {
        return static_cast<uint32_t>(bytes[off]) |
               (static_cast<uint32_t>(bytes[off + 1]) << 8) |
               (static_cast<uint32_t>(bytes[off + 2]) << 16) |
               (static_cast<uint32_t>(bytes[off + 3]) << 24);
    };
    const size_t sec8 = le32(0x18 + 8 * 4);
    bytes.resize(sec8 + 18u * 79u * 24u, 0);
    const size_t slot = sec8 + (0u * 79u + (60u - 13u)) * 24u;
    bytes[slot + 0] = 64;
    bytes[slot + 1] = 64;
    bytes[slot + 2] = 127;
    bytes[slot + 4] = 64;
    bytes[slot + 5] = 127;
    bytes[slot + 6] = 127;
    bytes[slot + 10] = 1;
    std::vector<uint8_t> wave(128, 0);
    for (size_t f = 2; f < 8; ++f) {
        const int16_t value = static_cast<int16_t>(6000 + 400 * f);
        wave[f * 2] = static_cast<uint8_t>(value & 0xFF);
        wave[f * 2 + 1] = static_cast<uint8_t>((value >> 8) & 0xFF);
    }
    const auto meta = sxg::sgp2::Metadata::parse(bytes);
    auto render = [&](const std::vector<uint8_t>& message) {
        sxg::Sgp2Engine engine;
        engine.configure(meta, wave, 44100, 32);
        engine.control_change(9, 91, 0);
        engine.control_change(9, 93, 0);
        engine.control_change(9, 7, 127);
        engine.control_change(9, 10, 64);
        engine.program_change(9, 0);
        engine.sysex(message);
        REQUIRE(engine.note_on(9, 60, 100));
        std::vector<int16_t> pcm(256 * 2, 0);
        REQUIRE(engine.render_block(256, pcm.data()));
        return pcm;
    };
    const std::vector<uint8_t> level_zero = {
        0xF0, 0x7F, 0x7F, 0x0A, 0x01, 0x09, 60, 0x07, 0x00, 0xF7};
    const std::vector<uint8_t> multi_restore = {
        0xF0, 0x7F, 0x7F, 0x0A, 0x01, 0x09, 60,
        0x07, 0x00, 0x07, 0x7F, 0xF7};
    const auto silent = render(level_zero);
    const auto audible = render(multi_restore);
    REQUIRE(std::all_of(silent.begin(), silent.end(),
                        [](int16_t v) { return v == 0; }));
    REQUIRE(std::any_of(audible.begin(), audible.end(),
                        [](int16_t v) { return v != 0; }));
}

TEST_CASE("SGP2 GS controller depths and channel-pressure amp affect output") {
    std::vector<uint8_t> varying_wave(128, 0);
    for (size_t f = 2; f < 40; ++f) {
        const int16_t value = static_cast<int16_t>(
            (static_cast<int>(f) % 2 == 0 ? 1 : -1) * (2000 + 300 * f));
        varying_wave[f * 2] = static_cast<uint8_t>(value & 0xFF);
        varying_wave[f * 2 + 1] = static_cast<uint8_t>((value >> 8) & 0xFF);
    }
    auto render = [&](const std::vector<uint8_t>& metadata_bytes,
                      const std::vector<uint8_t>& wave_data,
                      const std::vector<uint8_t>& message, int cc1,
                      int pressure) {
        const auto meta = sxg::sgp2::Metadata::parse(metadata_bytes);
        sxg::Sgp2Engine engine;
        engine.configure(meta, wave_data, 44100, 32);
        engine.control_change(0, 91, 0);
        engine.control_change(0, 93, 0);
        engine.control_change(0, 1, cc1);
        engine.sysex(message);
        REQUIRE(engine.note_on(0, 60, 100));
        if (pressure != 0) engine.channel_pressure(0, pressure);
        std::vector<int16_t> pcm(512 * 2, 0);
        REQUIRE(engine.render_block(512, pcm.data()));
        return pcm;
    };
    auto with_lfo_period = [](std::vector<uint8_t> bytes) {
        const auto le32 = [&](size_t off) {
            return static_cast<uint32_t>(bytes[off]) |
                   (static_cast<uint32_t>(bytes[off + 1]) << 8) |
                   (static_cast<uint32_t>(bytes[off + 2]) << 16) |
                   (static_cast<uint32_t>(bytes[off + 3]) << 24);
        };
        const size_t param_off = le32(0x18 + 3 * 4) + 4;
        const size_t leaf_off = param_off + 12;
        REQUIRE(leaf_off + 16 <= bytes.size());
        bytes[leaf_off + 1] = 20;  // non-zero LFO period index
        return bytes;
    };
    const auto loop_meta = with_lfo_period(make_looping_metadata());
    const auto filter_meta = with_lfo_period(make_filter_metadata());
    const auto loop_wave = make_loop_wave();
    auto gs_mod = [](int selector, int value) {
        return std::vector<uint8_t>{
            0xF0, 0x41, 0x10, 0x42, 0x12, 0x40, 0x21,
            static_cast<uint8_t>(selector), static_cast<uint8_t>(value),
            0x00, 0xF7};
    };
    // 40 2n 04: MW LFO pitch depth applies to CC1.
    REQUIRE(render(loop_meta, varying_wave, gs_mod(0x04, 0x00), 127, 0) !=
            render(loop_meta, varying_wave, gs_mod(0x04, 0x7F), 127, 0));
    // 40 2n 05: MW LFO filter depth applies to CC1 when a filter is active.
    REQUIRE(render(filter_meta, varying_wave, gs_mod(0x05, 0x00), 127, 0) !=
            render(filter_meta, varying_wave, gs_mod(0x05, 0x7F), 127, 0));
    // 40 2n 06: MW LFO amplitude depth applies to CC1.
    REQUIRE(render(loop_meta, loop_wave, gs_mod(0x06, 0x00), 127, 0) !=
            render(loop_meta, loop_wave, gs_mod(0x06, 0x7F), 127, 0));
    // 40 2n 22: channel-pressure amplitude destination.
    const auto amp = gs_mod(0x22, 0x7F);
    REQUIRE(render(loop_meta, loop_wave, amp, 0, 127) !=
            render(loop_meta, loop_wave, amp, 0, 0));
}

TEST_CASE("SGP2 key and velocity amplitude rate scaling match reference offsets") {
    auto base_bytes = make_metadata();
    auto le32_at = [&](size_t off) {
        return static_cast<uint32_t>(base_bytes[off]) |
               (static_cast<uint32_t>(base_bytes[off + 1]) << 8) |
               (static_cast<uint32_t>(base_bytes[off + 2]) << 16) |
               (static_cast<uint32_t>(base_bytes[off + 3]) << 24);
    };
    const size_t sample_off = le32_at(0x18 + 6 * 4);
    const size_t sec5 = le32_at(0x18 + 5 * 4);
    base_bytes[sample_off + 6] = 0x00;  // loop so the probe sustains
    const auto probe = sxg::sgp2::Metadata::parse(base_bytes);
    const size_t sub_off = probe.param_sub_block(0);
    REQUIRE(sub_off != 0);
    REQUIRE(sub_off + 33 <= base_bytes.size());
    std::vector<uint8_t> wave(128, 0);
    for (size_t f = 2; f < 36; ++f) {
        const double phase = 2.0 * 3.14159265358979323846 *
                             static_cast<double>((f - 2) % 32) / 32.0;
        const int16_t value =
            static_cast<int16_t>(12000.0 * std::sin(phase));
        wave[f * 2] = static_cast<uint8_t>(value & 0xFF);
        wave[f * 2 + 1] = static_cast<uint8_t>((value >> 8) & 0xFF);
    }
    auto configure_engine = [&](const std::vector<uint8_t>& bytes) {
        const auto meta = sxg::sgp2::Metadata::parse(bytes);
        sxg::Sgp2Engine engine;
        engine.configure(meta, wave, 44100, 32);
        engine.control_change(0, 91, 0);
        engine.control_change(0, 93, 0);
        return engine;
    };
    auto render_pcm = [&](sxg::Sgp2Engine& engine, int note, int velocity) {
        REQUIRE(engine.note_on(0, note, velocity));
        std::vector<int16_t> pcm(4096 * 2, 0);
        engine.render_block(4096, pcm.data());
        return pcm;
    };
    auto base_sub = [&](std::vector<uint8_t>& bytes) {
        bytes[sub_off + 1] = 128;  // fast attack
        bytes[sub_off + 2] = 32;   // decay1 rate
        bytes[sub_off + 3] = 0;
        bytes[sub_off + 7] = 255;
        bytes[sub_off + 8] = 0;
        bytes[sub_off + 9] = 255;  // decay to near-silence
        bytes[sub_off + 10] = 255;
        // Disable level curves and unused velocity rate curves.
        bytes[sub_off + 12] = 0xFF;
        bytes[sub_off + 13] = 0xFF;
        bytes[sub_off + 16] = 0xFF;
        bytes[sub_off + 17] = 0xFF;
        bytes[sub_off + 18] = 0xFF;
        bytes[sub_off + 19] = 0xFF;
        bytes[sub_off + 22] = 0xFF;
        bytes[sub_off + 23] = 0xFF;
    };

    // Key rate curve at key 24: curve byte 226 -> signed -30, scale nibble 4
    // (x5), offset = (-30*5)/16 = -9. An explicit decay1 index 23 must render
    // identically when the curve is disabled.
    auto key_curve = base_bytes;
    base_sub(key_curve);
    key_curve[sub_off + 14] = 0;
    key_curve[sub_off + 15] = 0;  // curve 0
    key_curve[sub_off + 30] = 0x04;
    key_curve[sec5 + 24] = 226;
    auto key_disabled = key_curve;
    key_disabled[sub_off + 14] = 0xFF;
    key_disabled[sub_off + 15] = 0xFF;
    key_disabled[sub_off + 2] = 23;
    auto key_a = configure_engine(key_curve);
    auto key_b = configure_engine(key_disabled);
    const auto key_pcm_a = render_pcm(key_a, 24, 100);
    const auto key_pcm_b = render_pcm(key_b, 24, 100);
    REQUIRE(std::any_of(key_pcm_a.begin(), key_pcm_a.end(),
                        [](int16_t v) { return v != 0; }));
    REQUIRE(key_pcm_a == key_pcm_b);

    // Velocity rate curve on decay1: at velocity 85 (position 84) curve byte
    // 226 -> -9 with high nibble 4 (x5); raw index 23 must match.
    auto vel_curve = base_bytes;
    base_sub(vel_curve);
    vel_curve[sub_off + 14] = 0xFF;
    vel_curve[sub_off + 15] = 0xFF;
    vel_curve[sub_off + 20] = 0;
    vel_curve[sub_off + 21] = 0;  // curve 0
    vel_curve[sub_off + 32] = 0x40;  // high nibble 4
    vel_curve[sec5 + 84] = 226;
    auto vel_disabled = vel_curve;
    vel_disabled[sub_off + 20] = 0xFF;
    vel_disabled[sub_off + 21] = 0xFF;
    vel_disabled[sub_off + 2] = 23;
    auto vel_a = configure_engine(vel_curve);
    auto vel_b = configure_engine(vel_disabled);
    const auto vel_pcm_a = render_pcm(vel_a, 60, 85);
    const auto vel_pcm_b = render_pcm(vel_b, 60, 85);
    REQUIRE(std::any_of(vel_pcm_a.begin(), vel_pcm_a.end(),
                        [](int16_t v) { return v != 0; }));
    REQUIRE(vel_pcm_a == vel_pcm_b);
}
