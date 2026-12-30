#pragma once

#include <filesystem>
#include <optional>
#include <string>

namespace sxg {

// Compile-time playback defaults. The browser/Emscripten builds default to
// the more capable playback behavior (extended pitch-bend range, immediate
// controller updates, and melodic channel-10 bank selection); desktop builds
// preserve the driver/VST-compatible defaults. config.ini keys still override
// these values when present.
#if defined(__EMSCRIPTEN__) || defined(__wasm__)
inline constexpr bool kAllowExtendedPitchBend = true;
inline constexpr bool kChannel10MelodicBankSelect = true;
inline constexpr bool kLagFreeControllers = true;
#else
inline constexpr bool kAllowExtendedPitchBend = false;
inline constexpr bool kChannel10MelodicBankSelect = false;
inline constexpr bool kLagFreeControllers = false;
#endif

// Native engine options loaded from an optional config.ini. Unknown keys are
// ignored so the file can also carry settings for the Python reference tools.
struct NativeConfig {
    // XG mode only: allow MIDI CC0/32 Bank Select on the default drum part
    // (MIDI channel 10 / part 10) to leave bank MSB 127 and select a melodic
    // voice. Desktop default false keeps channel 10 on the drum table;
    // Emscripten builds default true.
    bool channel10_melodic_bank_select = kChannel10MelodicBankSelect;

    // Opt in to fine-grained SMF event dispatch in sxg_native_tool
    // native-render: events are applied between 4-internal-frame voice
    // segments inside 512-frame engine blocks instead of at block boundaries.
    // Default false keeps the driver-style 512-frame event-drain quantum.
    // Partial F0..F7 SysEx segments are queued and emitted only on the
    // terminating F7 or an explicit flush. Experimental; never enabled by
    // the Emscripten defaults.
    bool fast_midi = false;

    // Opt in to RPN 0/0 pitch-bend sensitivity and RPN 0/2 coarse-tuning
    // values beyond the default +/-24 semitone clamp. Desktop default false
    // keeps the driver-compatible clamping; Emscripten builds default true.
    bool allow_extended_pitch_bend = kAllowExtendedPitchBend;

    // Mono legato portamento fix. When true (default), mono mode with
    // portamento retunes the active shared voice in place on Note On and
    // Note Off held-key restores. When false, reproduce the original/VST
    // (S-YXG50 and S-YXG2006LE) behavior where mono voice allocation is
    // bypassed while portamento is active, so gliding notes allocate new
    // voices like polyphonic portamento. Poly mode is unaffected.
    bool fix_broken_legato_porta = true;

    // Controller scheduling mode. When false (desktop default), match the
    // original driver's work-item dispatch: part-derived gain, pan, sends,
    // and LFO depths refresh through the 8-drain work-item rotation, while
    // dirty pitch/filter/envelope refreshes (including pitch bend and CC74/71)
    // apply on the next driver drain. When true, restore the previous
    // lag-free NativeEngine behavior where controller changes update active
    // voices immediately. Emscripten builds default true.
    bool lag_free_controllers = kLagFreeControllers;

    // Effect stage enables matching the original driver/VST defaults (all
    // enabled). Disabling a stage bypasses it without changing its type or
    // parameters, as command 14/0x1A..0x1C does in the original driver.
    // SGP2 has no variation audio chain; its variation flag gates the
    // external variation bus plane and is retained for interface parity.
    bool reverb = true;
    bool chorus = true;
    bool variation = true;

    // Optional SXG-Create-NF MU tone-map override (MUBasic / mu_basic_voice_map):
    // true selects the MU Basic rows from the MAP2 appendix, false selects
    // MU Native rows. Absent keeps the table's MAP2 default.
    std::optional<bool> mu_basic_voice_map;

    // Optional native defaults:
    //   polyphony = 512
    //   meta_bank = sxgbin41.tbl
    //   wave_bank = sxgwave4.tbl
    //   waveset = 2MB | 4MB
    std::optional<int> polyphony;
    std::optional<std::string> meta_bank;
    std::optional<std::string> wave_bank;
    std::optional<int> waveset;

    // Original-player playback engine image and PVL/SG plugin selection
    // (Windows 32-bit original driver/VxD playback only).
    std::optional<std::string> original_driver;
    // [original] plugin switches (original 32-bit player) and [native]
    // plugin switches (portable PVL/SG reconstruction used by
    // sxg_native_play, CLAP, and VST2). Native PVL/SG default to enabled;
    // set either key to false to restore base XG/AWM playback.
    bool pvl = false;
    bool sg = false;
    bool native_pvl = true;
    bool native_sg = true;
    // Alternate plugin-synth reset behavior (PVL/SG router). When true,
    // MIDI system resets dispose/recreate plugin voice engines instead of
    // retaining initialized VxD arenas with latched VL voice state. Default
    // false matches the original retained-engine behavior.
    bool alternate_plugin_synth_reset = false;
    std::optional<std::string> pvl_driver;
    std::optional<std::string> sg_driver;

    std::filesystem::path file_path;
    std::filesystem::path base_directory;
};

// Directory containing the running executable.
std::filesystem::path native_executable_directory();

// Finds config.ini using this search order:
//   1. SYXG50_CONFIG override (if set, missing path returns nullopt)
//   2. primary_directory and up to five ancestors
//   3. current working directory
std::optional<std::filesystem::path> find_native_config_file(
    const std::filesystem::path& primary_directory);

// Parses an INI-style key=value file. Supports #/; comments, optional
// [section] headers, quoted values, and a UTF-8 BOM. Unknown keys are ignored.
// Returns false and fills error on a malformed entry; out is untouched then.
bool load_native_config(const std::filesystem::path& path, NativeConfig& out,
                        std::string* error = nullptr);

// Resolves a path from config relative to the config file directory (falling
// back to the current working directory).
std::filesystem::path resolve_native_config_path(const NativeConfig& config,
                                                 const std::string& value);

}  // namespace sxg
