#include "sxg_plugin_router.hpp"

#include "sxg_sysex.hpp"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <limits>
#include <stdexcept>
#include <utility>

namespace sxg {
namespace {

constexpr uint8_t kSgModelId = 0x5D;
constexpr uint8_t kVlModelId = 0x4C;
constexpr uint8_t kCanonicalVlChannel = 2;
constexpr uint8_t kUnassignedChannel = 0xFF;
constexpr size_t kMaxSetupEvents = 8192;
constexpr size_t kMaxSetupSysexBytes = 1u << 20;
constexpr int kMaxPluginRenderFrames = 2048;

enum class VlSysexRoute { pass_through, drop, remap_part, remap_voice_assignment };

bool is_vl_bank(uint8_t bank_msb) {
    return bank_msb == 33 || bank_msb == 81 || bank_msb == 97;
}

bool is_sg_configuration(const std::vector<uint8_t>& bytes) {
    return bytes.size() >= 5 && bytes[0] == 0xF0 && bytes[1] == 0x43 &&
           bytes[3] == kSgModelId;
}

bool is_bank_select(uint32_t packed) {
    const uint8_t status = static_cast<uint8_t>(packed & 0xFF);
    if ((status & 0xF0) != 0xB0) {
        return false;
    }
    const uint8_t controller = static_cast<uint8_t>((packed >> 8) & 0x7F);
    return controller == 0 || controller == 32;
}

bool is_note_operation(uint32_t packed) {
    const uint8_t operation = static_cast<uint8_t>(packed & 0xF0);
    return operation == 0x80 || operation == 0x90;
}

bool has_held_notes(const std::array<uint16_t, 128>& notes) {
    return std::any_of(notes.begin(), notes.end(),
                       [](uint16_t count) { return count != 0; });
}

uint32_t remap_short_message(uint32_t packed, uint8_t native_channel) {
    const uint8_t status = static_cast<uint8_t>(packed & 0xFF);
    if (status < 0x80 || status >= 0xF0) {
        return packed;
    }
    return (packed & ~uint32_t{0x0F}) | (native_channel & 0x0F);
}

VlSysexRoute route_vl_sysex(const std::vector<uint8_t>& bytes,
                            const std::array<uint8_t, 16>& part_channels,
                            uint8_t source_channel) {
    const bool xg_parameter = bytes.size() >= 9 && bytes[0] == 0xF0 &&
                              bytes[1] == 0x43 && bytes[3] == kVlModelId;
    if (!xg_parameter) {
        return VlSysexRoute::pass_through;
    }
    if (bytes[4] == 0x08 || bytes[4] == 0x09) {
        const uint8_t part = bytes[5] & 0x0F;
        return bytes[5] < 16 && part_channels[part] == source_channel
                   ? VlSysexRoute::remap_part
                   : VlSysexRoute::drop;
    }
    if (bytes[4] == 0x70 && bytes[5] == 0x00) {
        return bytes[7] == source_channel
                   ? VlSysexRoute::remap_voice_assignment
                   : VlSysexRoute::drop;
    }
    return VlSysexRoute::pass_through;
}

bool parse_vl_voice_assignment(const std::vector<uint8_t>& bytes,
                               uint8_t& voice, uint8_t& channel) {
    if (bytes.size() < 9 || bytes[0] != 0xF0 || bytes[1] != 0x43 ||
        bytes[3] != kVlModelId || bytes[4] != 0x70 || bytes[5] != 0x00 ||
        bytes[6] >= 8 || bytes[7] >= 16) {
        return false;
    }
    voice = bytes[6];
    channel = bytes[7];
    return true;
}

}  // namespace

// ---- VlVoiceAllocator ----

void PluginRouter::VlVoiceAllocator::reset() {
    slots_.fill({});
    configured_channels_.fill(kUnassignedChannel);
    configured_ = false;
    clock_ = 0;
}

bool PluginRouter::VlVoiceAllocator::configure_voice(uint8_t voice,
                                                     uint8_t channel) {
    if (voice >= slots_.size() || channel >= 16) {
        return false;
    }
    configured_ = true;
    if (configured_channels_[voice] == channel) {
        return false;
    }
    configured_channels_[voice] = channel;
    slots_[voice] = {};
    return true;
}

PluginRouter::VlVoiceAllocator::Allocation
PluginRouter::VlVoiceAllocator::note_on(uint8_t channel, uint8_t note) {
    if (!configured_) {
        return note_on_monophonic(0, channel, note);
    }
    const size_t assigned = count_assigned(channel);
    if (assigned == 0) {
        return {};
    }
    if (assigned == 1) {
        return note_on_monophonic(find_configured(channel), channel, note);
    }
    uint8_t voice = find_idle(channel);
    if (voice == kNoVoice) {
        voice = find_unassigned(channel);
    }
    if (voice == kNoVoice) {
        voice = find_oldest(channel, false);
    }
    if (voice == kNoVoice) {
        voice = find_oldest(channel, true);
    }
    if (voice == kNoVoice) {
        return {};
    }
    auto& slot = slots_[voice];
    const Allocation result{voice, slot.channel != channel, slot.active};
    slot.channel = channel;
    slot.note = note;
    slot.active = true;
    slot.held_notes = {};
    slot.age = ++clock_;
    return result;
}

uint8_t PluginRouter::VlVoiceAllocator::note_off(uint8_t channel,
                                                 uint8_t note) {
    if (!configured_) {
        return note_off_monophonic(0, channel, note);
    }
    const size_t assigned = count_assigned(channel);
    if (assigned == 0) {
        return kNoVoice;
    }
    if (assigned == 1) {
        return note_off_monophonic(find_configured(channel), channel, note);
    }
    uint8_t found = kNoVoice;
    uint64_t oldest = std::numeric_limits<uint64_t>::max();
    for (uint8_t voice = 0; voice < slots_.size(); ++voice) {
        const auto& slot = slots_[voice];
        if (slot.active && slot.channel == channel && slot.note == note &&
            slot.age < oldest) {
            found = voice;
            oldest = slot.age;
        }
    }
    if (found != kNoVoice) {
        slots_[found].active = false;
    }
    return found;
}

uint8_t PluginRouter::VlVoiceAllocator::channel(uint8_t voice) const {
    return voice < slots_.size() ? slots_[voice].channel : kUnassignedChannel;
}

bool PluginRouter::VlVoiceAllocator::active(uint8_t voice) const {
    return voice < slots_.size() && slots_[voice].active;
}

void PluginRouter::VlVoiceAllocator::release_channel(uint8_t channel) {
    for (auto& slot : slots_) {
        if (slot.channel == channel) {
            slot.active = false;
            slot.held_notes = {};
        }
    }
}

PluginRouter::VlVoiceAllocator::Allocation
PluginRouter::VlVoiceAllocator::note_on_monophonic(uint8_t voice,
                                                   uint8_t channel,
                                                   uint8_t note) {
    auto& slot = slots_[voice];
    const bool reassigned = slot.channel != channel;
    const bool stole = slot.active;
    if (reassigned) {
        slot.held_notes = {};
    }
    slot.channel = channel;
    slot.note = note;
    if (slot.held_notes[note] != std::numeric_limits<uint16_t>::max()) {
        ++slot.held_notes[note];
    }
    slot.active = true;
    slot.age = ++clock_;
    return {voice, reassigned, stole};
}

uint8_t PluginRouter::VlVoiceAllocator::note_off_monophonic(uint8_t voice,
                                                            uint8_t channel,
                                                            uint8_t note) {
    if (voice == kNoVoice ||
        slots_[voice].channel == kUnassignedChannel) {
        return kNoVoice;
    }
    auto& slot = slots_[voice];
    if (slot.channel == channel && slot.held_notes[note] != 0) {
        --slot.held_notes[note];
    }
    slot.active = false;
    for (const auto count : slot.held_notes) {
        if (count != 0) {
            slot.active = true;
            break;
        }
    }
    return voice;
}

size_t PluginRouter::VlVoiceAllocator::count_assigned(uint8_t channel) const {
    size_t count = 0;
    for (const auto configured : configured_channels_) {
        count += configured == channel ? 1u : 0u;
    }
    return count;
}

uint8_t PluginRouter::VlVoiceAllocator::find_configured(uint8_t channel) const {
    for (uint8_t voice = 0; voice < slots_.size(); ++voice) {
        if (configured_channels_[voice] == channel) {
            return voice;
        }
    }
    return kNoVoice;
}

uint8_t PluginRouter::VlVoiceAllocator::find_idle(uint8_t channel) const {
    for (uint8_t voice = 0; voice < slots_.size(); ++voice) {
        if (!slots_[voice].active && slots_[voice].channel == channel) {
            return voice;
        }
    }
    return kNoVoice;
}

uint8_t PluginRouter::VlVoiceAllocator::find_unassigned(uint8_t channel) const {
    for (uint8_t voice = 0; voice < slots_.size(); ++voice) {
        if (configured_channels_[voice] == channel &&
            slots_[voice].channel == kUnassignedChannel) {
            return voice;
        }
    }
    return kNoVoice;
}

uint8_t PluginRouter::VlVoiceAllocator::find_oldest(uint8_t channel,
                                                    bool active) const {
    uint8_t found = kNoVoice;
    uint64_t oldest = std::numeric_limits<uint64_t>::max();
    for (uint8_t voice = 0; voice < slots_.size(); ++voice) {
        if (configured_channels_[voice] == channel &&
            slots_[voice].active == active &&
            slots_[voice].age < oldest) {
            found = voice;
            oldest = slots_[voice].age;
        }
    }
    return found;
}

// ---- PluginRouter ----

PluginRouter::PluginRouter(Options options) : options_(std::move(options)) {
    reset_routing();
}

PluginRouter::~PluginRouter() = default;

void PluginRouter::initialize() {
    reset_routing();
    // The cores are 44.1 kHz-only; the host clock is independent, because
    // render_bus resamples the planes to Options::output_rate_hz.
    const int host_rate = options_.output_rate_hz > 0
                              ? options_.output_rate_hz
                              : 44100;
    bus_ratio_ = host_rate == 44100
                     ? 1.0
                     : 44100.0 / static_cast<double>(host_rate);
    reset_bus_resampler();
    if (options_.rate_hz != 44100) {
        if (options_.verbose &&
            (options_.pvl_enabled || options_.sg_enabled)) {
            std::fprintf(stderr,
                         "PVL/SG plugin engines require a 44100 Hz engine "
                         "clock; disabled\n");
        }
        pvl_active_ = false;
        sg_active_ = false;
        return;
    }
    clear_pvl_pending();
    for (auto& engine : preloaded_) {
        engine.reset();
    }
    if (options_.pvl_enabled && !pvl_disabled_) {
        pvl_active_ = true;
        explicit_assignments_ = false;
        allocator_.reset();
        vl_setup_.clear();
        vl_setup_sysex_bytes_ = 0;
        vl_setup_frozen_ = false;
        for (auto& voice : voices_) {
            voice.engine.reset();
            voice.channel = kUnassignedChannel;
            voice.started = false;
            voice.prepared = false;
        }
        // Preload the voice-engine pool off the audio path so the first note
        // on a voice slot does not pay arena/image initialization latency.
        for (auto& engine : preloaded_) {
            try {
                auto pvl = std::make_unique<PvlEngine>();
                pvl->load(std::string());
                pvl->initialize(1, options_.rate_hz);
                engine = std::move(pvl);
            } catch (const std::exception& error) {
                if (options_.verbose) {
                    std::fprintf(
                        stderr,
                        "PVL disabled after initialization failure: %s\n",
                        error.what());
                }
                disable_pvl();
                break;
            }
        }
    }
    if (options_.sg_enabled && !sg_disabled_) {
        sg_active_ = true;
        sg_started_ = false;
        sg_setup_.clear();
        sg_setup_sysex_bytes_ = 0;
        sg_setup_frozen_ = false;
    }
}

void PluginRouter::reset_routing() {
    bank_msb_.fill(0);
    bank_lsb_.fill(0);
    for (uint8_t i = 0; i < 16; ++i) {
        part_rcv_channel_[i] = i;
    }
    bank_select_receive_.fill(true);
    held_vl_notes_.fill({});
    held_xg_notes_.fill({});
    held_vl_sustain_.fill(false);
    held_xg_sustain_.fill(false);
}

void PluginRouter::disable_pvl() {
    pvl_disabled_ = true;
    pvl_active_ = false;
    clear_pvl_pending();
    for (auto& engine : preloaded_) {
        if (engine) {
            engine->dispose();
            engine.reset();
        }
    }
    for (auto& voice : voices_) {
        if (voice.engine) {
            voice.engine->dispose();
            voice.engine.reset();
        }
        voice.channel = kUnassignedChannel;
        voice.started = false;
        voice.prepared = false;
    }
    allocator_.reset();
    explicit_assignments_ = false;
    vl_setup_.clear();
    vl_setup_sysex_bytes_ = 0;
    vl_setup_frozen_ = false;
    held_vl_notes_.fill({});
    held_vl_sustain_.fill(false);
}

void PluginRouter::disable_sg() {
    sg_disabled_ = true;
    sg_active_ = false;
    sg_started_ = false;
    sg_route_mask_ = 0;
    sg_.reset();
}

bool PluginRouter::create_sg() {
    try {
        auto engine = std::make_unique<SgEngine>();
        engine->load(std::string());
        engine->initialize(options_.rate_hz);
        sg_ = std::move(engine);
        return true;
    } catch (const std::exception& error) {
        if (options_.verbose) {
            std::fprintf(stderr, "SG disabled after initialization failure: %s\n",
                         error.what());
        }
        disable_sg();
        return false;
    }
}

void PluginRouter::replay_sg_setup() {
    if (!sg_) {
        return;
    }
    for (const auto& event : sg_setup_) {
        if (event.sysex) {
            sg_->send_long(event.bytes);
        } else {
            sg_->send_short(static_cast<uint8_t>(event.packed & 0xFF),
                            static_cast<uint8_t>((event.packed >> 8) & 0xFF),
                            static_cast<uint8_t>((event.packed >> 16) & 0xFF));
        }
    }
    sg_setup_.clear();
    sg_setup_sysex_bytes_ = 0;
    sg_setup_frozen_ = true;
}

PluginRouter::Destination PluginRouter::route_short(uint32_t packed) {
    const uint8_t status = static_cast<uint8_t>(packed & 0xFF);
    if (status < 0x80 || status >= 0xF0) {
        return Destination::xg;
    }
    const uint8_t channel = static_cast<uint8_t>(status & 0x0F);
    const uint8_t operation = static_cast<uint8_t>(status & 0xF0);
    const uint8_t data1 = static_cast<uint8_t>((packed >> 8) & 0x7F);
    const uint8_t data2 = static_cast<uint8_t>((packed >> 16) & 0x7F);
    const bool note_on = operation == 0x90 && data2 != 0;
    const bool note_off = operation == 0x80 || (operation == 0x90 && data2 == 0);
    const bool sustain = operation == 0xB0 && data1 == 64;
    const bool clears =
        operation == 0xB0 && (data1 == 120 || data1 == 123);
    const bool retained_vl_note_release =
        note_off && held_vl_notes_[channel][data1] != 0;
    const bool retained_vl_sustain_release =
        sustain && data2 < 64 && held_vl_sustain_[channel];
    const bool retained_vl_all_notes_off =
        clears && (has_held_notes(held_vl_notes_[channel]) ||
                   held_vl_sustain_[channel]);
    const bool retained_xg_note_release =
        note_off && held_xg_notes_[channel][data1] != 0;
    const bool retained_xg_sustain_release =
        sustain && data2 < 64 && held_xg_sustain_[channel];
    const bool retained_xg_all_notes_off =
        clears && (has_held_notes(held_xg_notes_[channel]) ||
                   held_xg_sustain_[channel]);

    if (operation == 0xB0 && data1 == 0) {
        if (bank_select_receive_[channel]) {
            bank_msb_[channel] = data2;
        }
    } else if (operation == 0xB0 && data1 == 32) {
        if (bank_select_receive_[channel]) {
            bank_lsb_[channel] = data2;
        }
    }
    const bool is_vl = pvl_active_ && is_vl_bank(
        static_cast<uint8_t>(bank_msb_[channel]));
    if (note_on) {
        auto& count = is_vl ? held_vl_notes_[channel][data1]
                            : held_xg_notes_[channel][data1];
        if (count != std::numeric_limits<uint16_t>::max()) {
            ++count;
        }
    } else if (note_off) {
        if (held_vl_notes_[channel][data1] != 0) {
            --held_vl_notes_[channel][data1];
        }
        if (held_xg_notes_[channel][data1] != 0) {
            --held_xg_notes_[channel][data1];
        }
    }
    if (sustain) {
        if (data2 >= 64) {
            (is_vl ? held_vl_sustain_[channel] : held_xg_sustain_[channel]) = true;
        } else {
            held_vl_sustain_[channel] = false;
            held_xg_sustain_[channel] = false;
        }
    }
    if (clears) {
        held_vl_notes_[channel].fill(0);
        held_xg_notes_[channel].fill(0);
    }
    if (is_bank_select(packed)) {
        return Destination::both;
    }
    if (!is_vl && (retained_vl_note_release || retained_vl_sustain_release ||
                   retained_vl_all_notes_off)) {
        return Destination::both;
    }
    if (is_vl && (retained_xg_note_release || retained_xg_sustain_release ||
                  retained_xg_all_notes_off)) {
        return Destination::both;
    }
    return is_vl ? Destination::vl : Destination::xg;
}

// ---- PVL voice engine pool ----

void PluginRouter::record_vl_setup_short(uint8_t channel, uint32_t packed) {
    if (vl_setup_frozen_) {
        return;
    }
    if (vl_setup_.size() >= kMaxSetupEvents) {
        vl_setup_frozen_ = true;
        return;
    }
    SetupEvent event;
    event.sysex = false;
    event.channel = channel;
    event.packed = packed;
    vl_setup_.push_back(std::move(event));
}

void PluginRouter::record_vl_setup_sysex(
    const std::vector<uint8_t>& bytes) {
    if (vl_setup_frozen_) {
        return;
    }
    if (vl_setup_.size() >= kMaxSetupEvents ||
        bytes.size() > kMaxSetupSysexBytes - vl_setup_sysex_bytes_) {
        vl_setup_frozen_ = true;
        return;
    }
    SetupEvent event;
    event.sysex = true;
    event.bytes = bytes;
    vl_setup_sysex_bytes_ += bytes.size();
    vl_setup_.push_back(std::move(event));
}

void PluginRouter::apply_xg_part_sysex(const std::vector<uint8_t>& bytes) {
    uint8_t part = 0;
    uint8_t low = 0;
    const uint8_t* data = nullptr;
    size_t len = 0;
    if (!decode_xg_part_sysex(bytes, part, low, data, len) || len == 0) {
        return;
    }
    if (low == 0x04) {
        const uint8_t channel = data[0] & 0x7F;
        part_rcv_channel_[part] = channel >= 0x40 ? 127 : channel;
        return;
    }
    const uint8_t channel = part_rcv_channel_[part];
    if (channel >= 16) {
        return;
    }
    if (low == 0x01) {
        bank_msb_[channel] = data[0] & 0x7F;
    } else if (low == 0x02) {
        bank_lsb_[channel] = data[0] & 0x7F;
    } else if (low == 0x40) {
        bank_select_receive_[channel] = (data[0] & 0x7F) != 0;
    }
}

void PluginRouter::send_vl_sysex(PvlEngine& engine,
                                 const std::vector<uint8_t>& bytes,
                                 uint8_t source_channel,
                                 uint8_t native_channel) {
    const VlSysexRoute route =
        route_vl_sysex(bytes, part_rcv_channel_, source_channel);
    if (route == VlSysexRoute::pass_through) {
        engine.send_long(bytes);
        return;
    }
    if (route == VlSysexRoute::drop) {
        return;
    }
    std::vector<uint8_t> remapped = bytes;
    if (route == VlSysexRoute::remap_part) {
        remapped[5] = native_channel;
    } else {
        remapped[6] = 0;
        remapped[7] = native_channel;
    }
    engine.send_long(remapped);
}

void PluginRouter::send_vl_short(PvlEngine& engine, uint32_t packed,
                                 uint8_t native_channel) {
    const uint32_t native = remap_short_message(packed, native_channel);
    const uint8_t status = static_cast<uint8_t>(native & 0xFF);
    const uint8_t d1 = static_cast<uint8_t>((native >> 8) & 0xFF);
    const uint8_t d2 = static_cast<uint8_t>((native >> 16) & 0xFF);
    engine.send_short(status, d1, d2);
}

void PluginRouter::warmup_pvl_engine(PvlEngine& engine) {
    std::array<int16_t, 512> dry{};
    std::array<int16_t, 512> reverb{};
    std::array<int16_t, 512> chorus{};
    std::array<int16_t, 512> variation{};
    engine.render(dry.data(), reverb.data(), chorus.data(),
                  variation.data(), 256);
}

void PluginRouter::replay_vl_setup(VlVoiceRuntime& voice,
                                   uint8_t native_channel) {
    if (!voice.engine) {
        return;
    }
    for (const auto& event : vl_setup_) {
        if (!event.sysex) {
            if (event.channel == voice.channel) {
                send_vl_short(*voice.engine, event.packed, native_channel);
            }
        } else {
            send_vl_sysex(*voice.engine, event.bytes, voice.channel,
                          native_channel);
        }
    }
}

void PluginRouter::reset_vl_voice(VlVoiceRuntime& voice,
                                  uint8_t previous_native_channel,
                                  uint8_t native_channel) {
    if (!voice.engine) {
        return;
    }
    for (const auto& event : vl_setup_) {
        if (event.sysex) {
            send_vl_sysex(*voice.engine, event.bytes, voice.channel,
                          native_channel);
        }
    }
    if (previous_native_channel != kUnassignedChannel) {
        send_vl_short(*voice.engine, 0x000078B0u, previous_native_channel);
    }
    send_vl_short(*voice.engine, 0x000078B0u, native_channel);
    for (const auto& event : vl_setup_) {
        if (!event.sysex && event.channel == voice.channel) {
            send_vl_short(*voice.engine, event.packed, native_channel);
        }
    }
    warmup_pvl_engine(*voice.engine);
    voice.prepared = true;
}

bool PluginRouter::ensure_voice_engine(uint8_t voice_index,
                                       uint8_t source_channel) {
    if (voice_index >= voices_.size() || !pvl_active_) {
        return false;
    }
    auto& voice = voices_[voice_index];
    if (!voice.engine) {
        try {
            std::unique_ptr<PvlEngine> engine;
            if (voice_index < preloaded_.size() && preloaded_[voice_index]) {
                engine = std::move(preloaded_[voice_index]);
            } else {
                engine = std::make_unique<PvlEngine>();
                engine->load(std::string());
                engine->initialize(1, options_.rate_hz);
            }
            voice.engine = std::move(engine);
            voice.channel = source_channel;
            voice.started = false;
            voice.prepared = false;
            const uint8_t native_channel =
                explicit_assignments_ ? kCanonicalVlChannel : source_channel;
            replay_vl_setup(voice, native_channel);
            warmup_pvl_engine(*voice.engine);
            voice.prepared = true;
        } catch (const std::exception& error) {
            if (options_.verbose) {
                std::fprintf(stderr,
                             "PVL disabled after initialization failure: %s\n",
                             error.what());
            }
            disable_pvl();
            return false;
        }
    } else if (voice.channel != source_channel) {
        const uint8_t previous_channel = voice.channel;
        const uint8_t previous_native =
            explicit_assignments_ ? kCanonicalVlChannel : previous_channel;
        voice.channel = source_channel;
        try {
            const uint8_t native_channel =
                explicit_assignments_ ? kCanonicalVlChannel : source_channel;
            reset_vl_voice(voice, previous_native, native_channel);
        } catch (const std::exception& error) {
            if (options_.verbose) {
                std::fprintf(stderr,
                             "PVL disabled after channel reset failure: %s\n",
                             error.what());
            }
            disable_pvl();
            return false;
        }
    }
    return true;
}

bool PluginRouter::process_vl_short(uint32_t packed) {
    const uint8_t status = static_cast<uint8_t>(packed & 0xFF);
    const uint8_t channel = static_cast<uint8_t>(status & 0x0F);
    const uint8_t operation = static_cast<uint8_t>(status & 0xF0);
    const uint8_t data1 = static_cast<uint8_t>((packed >> 8) & 0x7F);
    const uint8_t data2 = static_cast<uint8_t>((packed >> 16) & 0x7F);
    const bool note_on = operation == 0x90 && data2 != 0;
    const bool note_off =
        operation == 0x80 || (operation == 0x90 && data2 == 0);
    const uint8_t native_channel =
        explicit_assignments_ ? kCanonicalVlChannel : channel;

    if (note_on) {
        const auto allocation = allocator_.note_on(channel, data1);
        if (allocation.voice == VlVoiceAllocator::kNoVoice) {
            return true;
        }
        if (!ensure_voice_engine(allocation.voice, channel)) {
            return false;
        }
        auto& voice = voices_[allocation.voice];
        send_vl_short(*voice.engine, packed, native_channel);
        voice.started = true;
        return true;
    }
    if (note_off) {
        const uint8_t voice_index = allocator_.note_off(channel, data1);
        if (voice_index != VlVoiceAllocator::kNoVoice &&
            voice_index < voices_.size() && voices_[voice_index].engine) {
            send_vl_short(*voices_[voice_index].engine, packed, native_channel);
        }
        return true;
    }

    record_vl_setup_short(channel, packed);
    if (operation == 0xB0 && (data1 == 120 || data1 == 123)) {
        allocator_.release_channel(channel);
    }
    for (auto& voice : voices_) {
        if (voice.engine && voice.channel == channel) {
            send_vl_short(*voice.engine, packed, native_channel);
        }
    }
    return true;
}

void PluginRouter::reset_pvl_playback() {
    clear_pvl_pending();
    for (auto& voice : voices_) {
        if (voice.engine) {
            if (options_.alternate_plugin_synth_reset) {
                // Alternate plugin-synth reset: a system reset must clear
                // the VL physical-model state, not only silence the current
                // note. Reusing the initialized VxD arena after a stop and
                // restart leaves per-voice pitch/EG state latched. Rebuild
                // the voice engine from a clean arena; setup SysEx recorded
                // after this reset is replayed by ensure_voice_engine().
                voice.engine->dispose();
                voice.engine.reset();
            } else if (voice.channel != kUnassignedChannel) {
                const uint8_t native_channel =
                    explicit_assignments_ ? kCanonicalVlChannel
                                          : voice.channel;
                try {
                    send_vl_short(*voice.engine, 0x000078B0u, native_channel);
                } catch (...) {
                    voice.engine->dispose();
                    voice.engine.reset();
                }
            }
        }
        voice.channel = kUnassignedChannel;
        voice.started = false;
        voice.prepared = false;
    }
    allocator_.reset();
    explicit_assignments_ = false;
    vl_setup_.clear();
    vl_setup_sysex_bytes_ = 0;
    vl_setup_frozen_ = false;
}

void PluginRouter::process_vl_sysex(const std::vector<uint8_t>& bytes,
                                    bool reset) {
    if (!pvl_active_) {
        return;
    }
    if (reset) {
        reset_pvl_playback();
    }
    record_vl_setup_sysex(bytes);

    uint8_t assigned_voice = 0;
    uint8_t assigned_channel = 0;
    const bool is_assignment =
        parse_vl_voice_assignment(bytes, assigned_voice, assigned_channel);

    for (auto& voice : voices_) {
        if (!voice.engine) {
            continue;
        }
        const uint8_t native_channel =
            explicit_assignments_ ? kCanonicalVlChannel : voice.channel;
        try {
            send_vl_sysex(*voice.engine, bytes, voice.channel, native_channel);
        } catch (const std::exception& error) {
            if (options_.verbose) {
                std::fprintf(stderr,
                             "PVL disabled after SysEx failure: %s\n",
                             error.what());
            }
            disable_pvl();
            return;
        }
    }

    if (is_assignment) {
        const bool was_explicit = explicit_assignments_;
        explicit_assignments_ = true;
        const bool changed =
            allocator_.configure_voice(assigned_voice, assigned_channel);
        auto reset_assignment = [&](VlVoiceRuntime& voice,
                                    bool previous_explicit) {
            if (voice.engine && voice.channel != kUnassignedChannel) {
                const uint8_t previous_native =
                    previous_explicit ? kCanonicalVlChannel : voice.channel;
                try {
                    send_vl_short(*voice.engine, 0x000078B0u,
                                  previous_native);
                } catch (...) {
                    voice.engine->dispose();
                    voice.engine.reset();
                }
            }
            voice.channel = kUnassignedChannel;
            voice.started = false;
            voice.prepared = false;
        };
        if (changed && assigned_voice < voices_.size()) {
            reset_assignment(voices_[assigned_voice], was_explicit);
        }
        if (!was_explicit) {
            for (size_t index = 0; index < voices_.size(); ++index) {
                if (changed && index == assigned_voice) {
                    continue;
                }
                reset_assignment(voices_[index], false);
            }
        }
    }
}

// ---- SG lazy setup ----

bool PluginRouter::process_sg_sysex(const std::vector<uint8_t>& bytes) {
    if (!sg_active_ || sg_disabled_) {
        return true;
    }
    if (!sg_started_) {
        if (!is_sg_configuration(bytes)) {
            if (!sg_setup_frozen_) {
                if (sg_setup_.size() >= kMaxSetupEvents ||
                    bytes.size() > kMaxSetupSysexBytes - sg_setup_sysex_bytes_) {
                    sg_setup_frozen_ = true;
                } else {
                    SetupEvent event;
                    event.sysex = true;
                    event.bytes = bytes;
                    sg_setup_.push_back(std::move(event));
                    sg_setup_sysex_bytes_ += bytes.size();
                }
            }
            return true;
        }
        if (!create_sg()) {
            return false;
        }
        try {
            replay_sg_setup();
            sg_->send_long(bytes);
            sg_started_ = true;
            sg_route_mask_ = sg_->route_mask();
        } catch (const std::exception& error) {
            if (options_.verbose) {
                std::fprintf(stderr, "SG disabled after SysEx failure: %s\n",
                             error.what());
            }
            disable_sg();
            return false;
        }
        return true;
    }
    try {
        sg_->send_long(bytes);
        sg_route_mask_ = sg_->route_mask();
    } catch (const std::exception& error) {
        if (options_.verbose) {
            std::fprintf(stderr, "SG disabled after SysEx failure: %s\n",
                         error.what());
        }
        disable_sg();
        return false;
    }
    return true;
}

// ---- Combined routing ----

void PluginRouter::process_short(uint8_t status, uint8_t d1, uint8_t d2,
                                 const BaseShortFn& base_short) {
    const uint32_t packed = static_cast<uint32_t>(status) |
                            (static_cast<uint32_t>(d1) << 8) |
                            (static_cast<uint32_t>(d2) << 16);
    const Destination destination = route_short(packed);
    bool send_base = destination != Destination::vl ||
                     !is_note_operation(packed);

    if (pvl_active_ && destination != Destination::xg) {
        bool handled = true;
        try {
            handled = process_vl_short(packed);
        } catch (const std::exception& error) {
            if (options_.verbose) {
                std::fprintf(stderr, "PVL disabled after MIDI failure: %s\n",
                             error.what());
            }
            disable_pvl();
            handled = false;
        }
        if (!handled && !pvl_active_) {
            send_base = true;
        }
    }

    if (sg_active_ && !sg_disabled_) {
        if (sg_started_ && sg_) {
            try {
                sg_->send_short(status, d1, d2);
            } catch (const std::exception& error) {
                if (options_.verbose) {
                    std::fprintf(stderr,
                                 "SG disabled after MIDI failure: %s\n",
                                 error.what());
                }
                disable_sg();
            }
            if (sg_started_ && is_note_operation(packed)) {
                const uint8_t channel = static_cast<uint8_t>(status & 0x0F);
                if ((sg_route_mask_ & (1u << channel)) != 0) {
                    send_base = false;
                }
            }
        } else if (!sg_setup_frozen_) {
            if (sg_setup_.size() >= kMaxSetupEvents) {
                sg_setup_frozen_ = true;
            } else {
                SetupEvent event;
                event.sysex = false;
                event.channel = static_cast<uint8_t>(status & 0x0F);
                event.packed = packed;
                sg_setup_.push_back(std::move(event));
            }
        }
    }

    if (send_base) {
        base_short(status, d1, d2);
    }
}

void PluginRouter::process_long(const std::vector<uint8_t>& bytes,
                                const BaseLongFn& base_long) {
    if (bytes.empty()) {
        return;
    }
    const SysExInfo info = classify_sysex(bytes);
    const bool reset = is_reset_sysex(info);
    base_long(bytes);
    if (reset) {
        reset_routing();
        if (info.kind == SysExKind::GmReset) {
            bank_select_receive_.fill(false);
        }
    } else {
        apply_xg_part_sysex(bytes);
    }
    if (pvl_active_) {
        try {
            process_vl_sysex(bytes, reset);
        } catch (const std::exception& error) {
            if (options_.verbose) {
                std::fprintf(stderr,
                             "PVL disabled after SysEx failure: %s\n",
                             error.what());
            }
            disable_pvl();
        }
    }
    if (sg_active_ && !sg_disabled_) {
        (void)process_sg_sysex(bytes);
    }
}

void PluginRouter::clear_pvl_pending() {
    pvl_pending_pos_ = 0;
    pvl_pending_remaining_ = 0;
}

void PluginRouter::render_pvl_cadence() {
    for (auto& plane : pvl_pending_) {
        plane.fill(0);
    }
    bool any_started = false;
    int16_t* const p0 = scratch_.data() + 0 * 2048 * 2;
    int16_t* const p1 = scratch_.data() + 1 * 2048 * 2;
    int16_t* const p2 = scratch_.data() + 2 * 2048 * 2;
    int16_t* const p3 = scratch_.data() + 3 * 2048 * 2;
    if (pvl_active_) {
        for (auto& voice : voices_) {
            if (!voice.engine || !voice.started) {
                continue;
            }
            any_started = true;
            try {
                std::memset(p0, 0,
                            static_cast<size_t>(kPvlRenderCadence) * 2 *
                                sizeof(int16_t));
                std::memset(p1, 0,
                            static_cast<size_t>(kPvlRenderCadence) * 2 *
                                sizeof(int16_t));
                std::memset(p2, 0,
                            static_cast<size_t>(kPvlRenderCadence) * 2 *
                                sizeof(int16_t));
                std::memset(p3, 0,
                            static_cast<size_t>(kPvlRenderCadence) * 2 *
                                sizeof(int16_t));
                voice.engine->render(p0, p1, p2, p3, kPvlRenderCadence);
                const int16_t* const planes[4] = {p0, p1, p2, p3};
                for (int plane = 0; plane < 4; ++plane) {
                    for (int i = 0; i < kPvlRenderCadence * 2; ++i) {
                        pvl_pending_[static_cast<size_t>(plane)]
                                    [static_cast<size_t>(i)] +=
                            planes[plane][i];
                    }
                }
            } catch (const std::exception& error) {
                if (options_.verbose) {
                    std::fprintf(stderr,
                                 "PVL disabled after render failure: %s\n",
                                 error.what());
                }
                disable_pvl();
                break;
            }
        }
    }
    pvl_pending_pos_ = 0;
    pvl_pending_remaining_ = any_started ? kPvlRenderCadence : 0;
}

void PluginRouter::add_engine_planes(const int16_t* dry,
                                     const int16_t* reverb,
                                     const int16_t* chorus,
                                     const int16_t* variation, int frames,
                                     int output_offset, PluginBus& bus) {
    const int16_t* const planes[4] = {dry, reverb, chorus, variation};
    for (int plane = 0; plane < 4; ++plane) {
        const int16_t* source = planes[plane];
        if (source == nullptr) {
            continue;
        }
        int32_t* destination =
            bus.plane[static_cast<size_t>(plane)].data() +
            static_cast<size_t>(output_offset) * 2u;
        for (int i = 0; i < frames * 2; ++i) {
            destination[i] += source[i];
        }
    }
}

void PluginRouter::reset_bus_resampler() {
    bus_src_pos_ = 0.0;
    bus_src_pending_.clear();
}

// Linear resampler from the fixed 44.1 kHz core clock to Options::
// output_rate_hz. Source frames accumulate in bus_src_pending_ and the
// fractional read position carries across host blocks, so arbitrary DAW buffer
// sizes stay continuous and phase-locked to the base engine clock.
void PluginRouter::render_bus(PluginBus& bus, int frames) {
    if (bus_ratio_ == 1.0) {
        fill_bus_44k(bus, frames);
        return;
    }

    bus.clear();
    if (frames <= 0) {
        return;
    }
    if (frames > kPluginBusMaxFrames) {
        frames = kPluginBusMaxFrames;
    }

    // Pull enough 44.1 kHz frames to cover the last interpolated sample plus
    // its second tap. fill_bus_44k zero-fills whatever the cores did not
    // render, so silence needs no special case below.
    const int needed = static_cast<int>(std::floor(
                           bus_src_pos_ + (frames - 1) * bus_ratio_)) + 2;
    while (static_cast<int>(bus_src_pending_.size()) < needed) {
        const int request = std::min(
            needed - static_cast<int>(bus_src_pending_.size()),
            kPluginBusMaxFrames);
        fill_bus_44k(bus_stage_, request);
        const int produced = bus_stage_.frames;
        if (produced <= 0) {
            break;
        }
        for (int f = 0; f < produced; ++f) {
            std::array<int32_t, kBusPlaneSamplesPerFrame> frame{};
            for (int plane = 0; plane < kPluginBusPlaneCount; ++plane) {
                const int32_t* source = bus_stage_.plane[static_cast<size_t>(plane)]
                                            .data() +
                                        static_cast<size_t>(f) * 2u;
                frame[static_cast<size_t>(plane) * 2u] = source[0];
                frame[static_cast<size_t>(plane) * 2u + 1u] = source[1];
            }
            bus_src_pending_.push_back(frame);
        }
    }

    const int last = static_cast<int>(bus_src_pending_.size()) - 1;
    for (int f = 0; f < frames; ++f) {
        const double position = bus_src_pos_ + f * bus_ratio_;
        int index = static_cast<int>(position);
        if (index > last) {
            index = last;
        }
        const int next = std::min(index + 1, last);
        double fraction = position - static_cast<double>(index);
        if (fraction < 0.0) {
            fraction = 0.0;
        } else if (fraction > 1.0) {
            fraction = 1.0;
        }
        const auto& a = bus_src_pending_[static_cast<size_t>(index)];
        const auto& b = bus_src_pending_[static_cast<size_t>(next)];
        for (int i = 0; i < kBusPlaneSamplesPerFrame; ++i) {
            const double value = a[static_cast<size_t>(i)] +
                                 (b[static_cast<size_t>(i)] -
                                  a[static_cast<size_t>(i)]) *
                                     fraction;
            bus.plane[static_cast<size_t>(i / 2)]
                     [static_cast<size_t>(f) * 2u +
                      static_cast<size_t>(i % 2)] = static_cast<int32_t>(value);
        }
    }
    bus.frames = frames;

    // Retire the source frames the block consumed and keep only the fractional
    // remainder as the next block's read position.
    const double consumed = bus_src_pos_ + frames * bus_ratio_;
    const int drop = static_cast<int>(consumed);
    if (drop > 0) {
        const size_t dropped =
            std::min(static_cast<size_t>(drop), bus_src_pending_.size());
        bus_src_pending_.erase(bus_src_pending_.begin(),
                              bus_src_pending_.begin() +
                                  static_cast<long>(dropped));
        bus_src_pos_ = consumed - static_cast<double>(dropped);
    }
}

void PluginRouter::fill_bus_44k(PluginBus& bus, int frames) {
    bus.clear();
    if (frames <= 0) {
        return;
    }
    if (frames > kPluginBusMaxFrames) {
        frames = kPluginBusMaxFrames;
    }
    bus.frames = frames;

    // PVL stores a 256-frame render cadence internally; host plugins may
    // request much smaller blocks. Render PVL in its native cadence and slice
    // the buffered planes so the engine state never advances in tiny pieces.
    if (pvl_active_) {
        int offset = 0;
        while (offset < frames) {
            if (pvl_pending_remaining_ <= 0) {
                render_pvl_cadence();
                if (pvl_pending_remaining_ <= 0) {
                    break;
                }
            }
            const int take =
                std::min(frames - offset, pvl_pending_remaining_);
            for (int plane = 0; plane < 4; ++plane) {
                int32_t* destination =
                    bus.plane[static_cast<size_t>(plane)].data() +
                    static_cast<size_t>(offset) * 2u;
                const int32_t* source =
                    pvl_pending_[static_cast<size_t>(plane)].data() +
                    static_cast<size_t>(pvl_pending_pos_) * 2u;
                for (int i = 0; i < take * 2; ++i) {
                    destination[i] += source[i];
                }
            }
            pvl_pending_pos_ += take;
            pvl_pending_remaining_ -= take;
            offset += take;
        }
    }

    int offset = 0;
    while (offset < frames) {
        const int chunk = std::min(frames - offset, kMaxPluginRenderFrames);
        int16_t* p0 = scratch_.data() + 0 * 2048 * 2;
        int16_t* p1 = scratch_.data() + 1 * 2048 * 2;
        int16_t* p2 = scratch_.data() + 2 * 2048 * 2;
        int16_t* p3 = scratch_.data() + 3 * 2048 * 2;
        if (sg_active_ && sg_started_ && sg_) {
            try {
                std::memset(p0, 0, static_cast<size_t>(chunk) * 2 * sizeof(int16_t));
                std::memset(p1, 0, static_cast<size_t>(chunk) * 2 * sizeof(int16_t));
                std::memset(p2, 0, static_cast<size_t>(chunk) * 2 * sizeof(int16_t));
                std::memset(p3, 0, static_cast<size_t>(chunk) * 2 * sizeof(int16_t));
                sg_->render(p0, p1, p2, p3, chunk);
                add_engine_planes(p0, p1, p2, p3, chunk, offset, bus);
            } catch (const std::exception& error) {
                if (options_.verbose) {
                    std::fprintf(stderr,
                                 "SG disabled after render failure: %s\n",
                                 error.what());
                }
                disable_sg();
            }
        }
        offset += chunk;
    }
}

}  // namespace sxg
