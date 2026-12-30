#include <catch2/catch_test_macros.hpp>

#include "sxg_config.hpp"

#include <filesystem>
#include <fstream>
#include <string>

TEST_CASE("repository config.ini loads", "[config]") {
    const auto path = std::filesystem::path(SXG_SOURCE_DIR) / "config.ini";
    sxg::NativeConfig config;
    std::string error;
    REQUIRE(sxg::load_native_config(path, config, &error));
    CHECK(error.empty());
    CHECK(config.file_path == path);
    CHECK(config.polyphony.has_value());
    REQUIRE(config.meta_bank.has_value());
    REQUIRE(config.wave_bank.has_value());
    CHECK(*config.meta_bank == "sxgbin41.tbl");
    CHECK(*config.wave_bank == "sxgwave4.tbl");
    CHECK_FALSE(config.original_driver.has_value());
    CHECK(config.native_pvl);
    CHECK(config.native_sg);
    CHECK_FALSE(config.alternate_plugin_synth_reset);
}

TEST_CASE("NativeConfig defaults", "[config]") {
    const sxg::NativeConfig config;
    CHECK_FALSE(config.channel10_melodic_bank_select);
    CHECK_FALSE(config.fast_midi);
    CHECK_FALSE(config.allow_extended_pitch_bend);
    CHECK(config.fix_broken_legato_porta);
    CHECK_FALSE(config.lag_free_controllers);
    CHECK(config.native_pvl);
    CHECK(config.native_sg);
    CHECK_FALSE(config.alternate_plugin_synth_reset);
    CHECK_FALSE(config.mu_basic_voice_map.has_value());
}

TEST_CASE("config values can be overridden", "[config]") {
    const auto path = std::filesystem::temp_directory_path() /
                      "sxg_config_override_test.ini";
    {
        std::ofstream out(path, std::ios::binary | std::ios::trunc);
        REQUIRE(out.good());
        out << "[native]\n"
               "polyphony = 64\n"
               "meta_bank = custom_meta.tbl\n"
               "wave_bank = custom_wave.tbl\n"
               "channel10_melodic_bank_select = true\n"
               "fast_midi = true\n"
               "allow_extended_pitch_bend = true\n"
               "fix_broken_legato_porta = false\n"
               "lag_free_controllers = true\n"
               "alternate_plugin_synth_reset = true\n"
               "MUBasic = 1\n"
               "pvl = true\n"
               "sg = true\n"
               "[original]\n"
               "driver = Sxgxgknl.vxd\n";
    }
    sxg::NativeConfig config;
    std::string error;
    REQUIRE(sxg::load_native_config(path, config, &error));
    std::error_code ec;
    std::filesystem::remove(path, ec);
    CHECK(error.empty());
    REQUIRE(config.polyphony.has_value());
    CHECK(*config.polyphony == 64);
    REQUIRE(config.meta_bank.has_value());
    CHECK(*config.meta_bank == "custom_meta.tbl");
    REQUIRE(config.wave_bank.has_value());
    CHECK(*config.wave_bank == "custom_wave.tbl");
    CHECK(config.channel10_melodic_bank_select);
    CHECK(config.fast_midi);
    CHECK(config.allow_extended_pitch_bend);
    CHECK_FALSE(config.fix_broken_legato_porta);
    CHECK(config.lag_free_controllers);
    CHECK(config.alternate_plugin_synth_reset);
    REQUIRE(config.original_driver.has_value());
    CHECK(*config.original_driver == "Sxgxgknl.vxd");
    CHECK(config.native_pvl);
    CHECK(config.native_sg);
    CHECK_FALSE(config.pvl);
    CHECK_FALSE(config.sg);
    REQUIRE(config.mu_basic_voice_map.has_value());
    CHECK(*config.mu_basic_voice_map);
}
