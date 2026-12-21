// Static tables extracted from sxgxgwdm.sys .rdata for the mode-1 voice
// renderer and related DSP paths.
#pragma once

#include <cstdint>
#include <string>
#include <vector>

namespace sxg {

struct StaticTables {
    std::vector<uint32_t> phase_table;  // dword_41BB0, 2048 entries
    std::vector<uint32_t> decay_table;  // dword_43BB0, 2050 entries
    std::vector<float> gain_table;      // dword_45BB8, 2048 floats
};

StaticTables load_static_tables(const std::string& path);
StaticTables parse_static_tables(const uint8_t* data, size_t size);

struct ParamTables {
    std::vector<uint32_t> table47cc0;  // 128 entries
    std::vector<uint32_t> table47d40;  // 64 entries
    std::vector<uint32_t> table47ec0;  // 128 entries
    std::vector<float> table47bc0;     // 32 floats (first entries used)
};

ParamTables load_param_tables(const std::string& path);
ParamTables parse_param_tables(const uint8_t* data, size_t size);

}  // namespace sxg
