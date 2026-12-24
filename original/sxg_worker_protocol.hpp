#pragma once

#include <cstdint>
#include <cstdio>
#include <string>
#include <vector>

namespace sxg::worker {

// Worker startup is performed with process arguments. After initialization
// succeeds the worker writes one status byte (0 = ok, 1 = error followed by a
// u32 length and UTF-8 message). Commands are then read from stdin and each
// command response starts with the same status encoding.
enum Command : uint8_t {
    kCommandEvent = 1,
    kCommandRender = 2,
    kCommandClose = 3,
};

inline void encode_u32(std::vector<uint8_t>& out, uint32_t value) {
    out.push_back(static_cast<uint8_t>(value & 0xFFu));
    out.push_back(static_cast<uint8_t>((value >> 8) & 0xFFu));
    out.push_back(static_cast<uint8_t>((value >> 16) & 0xFFu));
    out.push_back(static_cast<uint8_t>((value >> 24) & 0xFFu));
}

inline void encode_i32(std::vector<uint8_t>& out, int32_t value) {
    encode_u32(out, static_cast<uint32_t>(value));
}

inline bool read_exact(std::FILE* file, void* data, size_t size) {
    auto* cursor = static_cast<uint8_t*>(data);
    while (size > 0) {
        const size_t got = std::fread(cursor, 1, size, file);
        if (got == 0) {
            return false;
        }
        cursor += got;
        size -= got;
    }
    return true;
}

inline bool write_exact(std::FILE* file, const void* data, size_t size) {
    const auto* cursor = static_cast<const uint8_t*>(data);
    while (size > 0) {
        const size_t wrote = std::fwrite(cursor, 1, size, file);
        if (wrote == 0) {
            return false;
        }
        cursor += wrote;
        size -= wrote;
    }
    return std::fflush(file) == 0;
}

inline bool read_u8(std::FILE* file, uint8_t& value) {
    return read_exact(file, &value, sizeof(value));
}

inline bool read_u32(std::FILE* file, uint32_t& value) {
    uint8_t bytes[4]{};
    if (!read_exact(file, bytes, sizeof(bytes))) {
        return false;
    }
    value = static_cast<uint32_t>(bytes[0]) |
            (static_cast<uint32_t>(bytes[1]) << 8) |
            (static_cast<uint32_t>(bytes[2]) << 16) |
            (static_cast<uint32_t>(bytes[3]) << 24);
    return true;
}

inline bool read_i32(std::FILE* file, int32_t& value) {
    uint32_t raw = 0;
    if (!read_u32(file, raw)) {
        return false;
    }
    value = static_cast<int32_t>(raw);
    return true;
}

inline bool write_status_ok(std::FILE* file) {
    const uint8_t status = 0;
    return write_exact(file, &status, sizeof(status));
}

inline bool write_status_error(std::FILE* file, const std::string& message) {
    const uint8_t status = 1;
    if (!write_exact(file, &status, sizeof(status))) {
        return false;
    }
    std::vector<uint8_t> header;
    encode_u32(header, static_cast<uint32_t>(message.size()));
    if (!write_exact(file, header.data(), header.size())) {
        return false;
    }
    return message.empty() || write_exact(file, message.data(), message.size());
}

}  // namespace sxg::worker
