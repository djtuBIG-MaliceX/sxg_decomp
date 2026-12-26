#pragma once

#include <cstddef>
#include <cstdint>
#include <string>

namespace sxg {

// Owns an executable mapping of the signed LE VxD image used by the original
// Windows 95/98 S-YXG50 package. The image contains only internal fixups.
class LeImage {
public:
    explicit LeImage(const std::string& path);
    LeImage(const std::string& path, uintptr_t preferred_base,
            size_t object_alignment = 0x1000);
    ~LeImage();
    LeImage(const LeImage&) = delete;
    LeImage& operator=(const LeImage&) = delete;

    uint8_t* base() const noexcept { return base_; }
    size_t size() const noexcept { return size_; }

private:
    void load(const std::string& path, uintptr_t preferred_base,
              size_t object_alignment);
    void release() noexcept;

    uint8_t* base_ = nullptr;
    size_t size_ = 0;
};

}  // namespace sxg
