#include <catch2/catch_test_macros.hpp>

#include "sxg_config.hpp"

#include <filesystem>
#include <string>

TEST_CASE("repository config.ini loads", "[config]") {
    const auto path = std::filesystem::path(SXG_SOURCE_DIR) / "config.ini";
    sxg::NativeConfig config;
    std::string error;
    REQUIRE(sxg::load_native_config(path, config, &error));
    CHECK(error.empty());
    CHECK(config.polyphony.has_value());
    CHECK(*config.polyphony == 512);
    REQUIRE(config.meta_bank.has_value());
    CHECK(*config.meta_bank == "sxgbin41.tbl");
    REQUIRE(config.wave_bank.has_value());
    CHECK(*config.wave_bank == "sxgwave4.tbl");
    CHECK_FALSE(config.channel10_melodic_bank_select);
    CHECK_FALSE(config.fast_midi);
    CHECK_FALSE(config.allow_extended_pitch_bend);
}
