#include "sxg_engine.hpp"

#include "sxg_driver.hpp"

#if defined(_WIN32) && (defined(_M_IX86) || defined(__i386__))
#include "sxg_vxd_driver.hpp"
#endif

#include <cstdint>
#include <fstream>
#include <stdexcept>
#include <string>

namespace sxg {
namespace {

constexpr uint32_t kDosLfanewOffset = 0x3C;

uint32_t readU32(const uint8_t* bytes) {
    return static_cast<uint32_t>(bytes[0]) |
           (static_cast<uint32_t>(bytes[1]) << 8) |
           (static_cast<uint32_t>(bytes[2]) << 16) |
           (static_cast<uint32_t>(bytes[3]) << 24);
}

uint32_t readImageSignature(const std::string& path, uint8_t signature[4]) {
    std::ifstream input(path, std::ios::binary);
    if (!input) {
        throw std::runtime_error("cannot open " + path);
    }
    uint8_t dos_header[0x40] = {};
    input.read(reinterpret_cast<char*>(dos_header), sizeof(dos_header));
    if (input.gcount() != static_cast<std::streamsize>(sizeof(dos_header))) {
        throw std::runtime_error("unsupported original driver image: " + path);
    }
    const uint32_t lfanew = readU32(dos_header + kDosLfanewOffset);
    input.clear();
    input.seekg(static_cast<std::streamoff>(lfanew), std::ios::beg);
    if (!input) {
        throw std::runtime_error("unsupported original driver image: " + path);
    }
    input.read(reinterpret_cast<char*>(signature), 4);
    if (input.gcount() != 4) {
        throw std::runtime_error("unsupported original driver image: " + path);
    }
    return lfanew;
}

}  // namespace

std::unique_ptr<OriginalSynth> open_original_synth(
    const std::string& driver_path) {
    uint8_t signature[4] = {};
    (void)readImageSignature(driver_path, signature);
    const bool is_le = signature[0] == 'L' && signature[1] == 'E' &&
                       signature[2] == 0 && signature[3] == 0;
    const bool is_pe = signature[0] == 'P' && signature[1] == 'E' &&
                       signature[2] == 0 && signature[3] == 0;
    if (!is_le && !is_pe) {
        throw std::runtime_error("unsupported original driver image: " +
                                 driver_path);
    }
    if (is_pe) {
        auto engine = std::make_unique<OriginalEngine>();
        engine->load(driver_path);
        return engine;
    }
#if defined(_WIN32) && (defined(_M_IX86) || defined(__i386__))
    auto engine = std::make_unique<VxDEngine>();
    engine->load(driver_path);
    return engine;
#else
    throw std::runtime_error("VxD playback requires 32-bit Windows");
#endif
}

}  // namespace sxg
