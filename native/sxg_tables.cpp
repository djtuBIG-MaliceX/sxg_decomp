#include "sxg_tables.hpp"
#include "sxg_rom.hpp"

#include <cstring>
#include <stdexcept>

namespace sxg {

namespace {
constexpr size_t kPhaseBytes = 2048 * 4;
constexpr size_t kDecayBytes = 2050 * 4;
constexpr size_t kGainBytes = 2048 * 4;
constexpr size_t kTotalBytes = kPhaseBytes + kDecayBytes + kGainBytes;
}  // namespace

ParamTables parse_param_tables(const uint8_t* data, size_t size) {
    constexpr size_t kQueryBytes = (128 + 64 + 128) * 4 + 32 * 4;
    if (data == nullptr || size != kQueryBytes) {
        throw std::runtime_error("sxg_param_tables has unexpected size");
    }
    ParamTables tables;
    tables.table47cc0.resize(128);
    tables.table47d40.resize(64);
    tables.table47ec0.resize(128);
    tables.table47bc0.resize(32);
    size_t offset = 0;
    std::memcpy(tables.table47cc0.data(), data + offset, 128 * 4);
    offset += 128 * 4;
    std::memcpy(tables.table47d40.data(), data + offset, 64 * 4);
    offset += 64 * 4;
    std::memcpy(tables.table47ec0.data(), data + offset, 128 * 4);
    offset += 128 * 4;
    std::memcpy(tables.table47bc0.data(), data + offset, 32 * 4);
    return tables;
}

ParamTables load_param_tables(const std::string& path) {
    auto bytes = read_file(path);
    return parse_param_tables(bytes.data(), bytes.size());
}

StaticTables parse_static_tables(const uint8_t* data, size_t size) {
    if (data == nullptr || size != kTotalBytes) {
        throw std::runtime_error("sxg_tables has unexpected size");
    }
    StaticTables tables;
    tables.phase_table.resize(2048);
    tables.decay_table.resize(2050);
    tables.gain_table.resize(2048);
    std::memcpy(tables.phase_table.data(), data, kPhaseBytes);
    std::memcpy(tables.decay_table.data(), data + kPhaseBytes, kDecayBytes);
    std::memcpy(tables.gain_table.data(), data + kPhaseBytes + kDecayBytes,
                kGainBytes);
    return tables;
}

StaticTables load_static_tables(const std::string& path) {
    auto bytes = read_file(path);
    return parse_static_tables(bytes.data(), bytes.size());
}

}  // namespace sxg
