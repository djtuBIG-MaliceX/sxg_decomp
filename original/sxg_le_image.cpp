#include "sxg_le_image.hpp"

#ifndef NOMINMAX
#define NOMINMAX
#endif
#ifdef _WIN32
#include <windows.h>
#endif

#include <algorithm>
#include <cstdint>
#include <fstream>
#include <limits>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace sxg {

#if defined(_WIN32) && (defined(_M_IX86) || defined(__i386__))

namespace {

constexpr size_t kDosHeaderSize = 0x40;
constexpr size_t kLeHeaderSize = 0xC4;
constexpr size_t kLePageCount = 0x14;
constexpr size_t kLePageSize = 0x28;
constexpr size_t kLeLastPageSize = 0x2C;
constexpr size_t kLeObjectTable = 0x40;
constexpr size_t kLeObjectCount = 0x44;
constexpr size_t kLePageTable = 0x48;
constexpr size_t kLeFixupPageTable = 0x68;
constexpr size_t kLeFixupRecordTable = 0x6C;
constexpr size_t kLeImportModuleTable = 0x70;
constexpr size_t kLeImportModuleCount = 0x74;
constexpr size_t kLeDataPages = 0x80;
constexpr size_t kObjectRecordSize = 0x18;
constexpr size_t kObjectAlignment = 0x1000;
constexpr uint32_t kMaximumPageSize = 0x100000;
constexpr uint8_t kSourceTypeMask = 0x0F;
constexpr uint8_t kSourceListFlag = 0x20;
constexpr uint8_t kSource32BitOffset = 7;
constexpr uint8_t kSource32BitRelative = 8;
constexpr uint8_t kTargetTypeMask = 0x03;
constexpr uint8_t kTargetInternal = 0;
constexpr uint8_t kTargetAdditive = 0x04;
constexpr uint8_t kTarget32BitOffset = 0x10;
constexpr uint8_t kTarget32BitAdditive = 0x20;
constexpr uint8_t kTarget16BitObject = 0x40;

[[noreturn]] void fail(const std::string& path, const std::string& message) {
    throw std::runtime_error(path + ": " + message);
}

std::string hexValue(uint64_t value) {
    std::ostringstream out;
    out << "0x" << std::hex << value;
    return out.str();
}

std::vector<uint8_t> readFile(const std::string& path) {
    std::ifstream input(path, std::ios::binary | std::ios::ate);
    if (!input) {
        fail(path, "cannot open LE image");
    }
    const std::streamoff end = input.tellg();
    if (end <= 0) {
        fail(path, "empty LE image");
    }
    std::vector<uint8_t> bytes(static_cast<size_t>(end));
    input.seekg(0);
    input.read(reinterpret_cast<char*>(bytes.data()), end);
    if (!input) {
        fail(path, "cannot read LE image");
    }
    return bytes;
}

void requireRange(const std::string& path, const std::vector<uint8_t>& bytes,
                  size_t offset, size_t size, const char* what) {
    if (offset > bytes.size() || size > bytes.size() - offset) {
        fail(path, std::string("truncated LE ") + what + " at file offset " +
                       hexValue(offset));
    }
}

uint16_t read16(const std::vector<uint8_t>& bytes, size_t offset) {
    return static_cast<uint16_t>(bytes[offset]) |
           (static_cast<uint16_t>(bytes[offset + 1]) << 8);
}

uint32_t read32(const std::vector<uint8_t>& bytes, size_t offset) {
    return static_cast<uint32_t>(bytes[offset]) |
           (static_cast<uint32_t>(bytes[offset + 1]) << 8) |
           (static_cast<uint32_t>(bytes[offset + 2]) << 16) |
           (static_cast<uint32_t>(bytes[offset + 3]) << 24);
}

uint32_t readPageNumber(const std::vector<uint8_t>& bytes, size_t offset) {
    return (static_cast<uint32_t>(bytes[offset]) << 16) |
           (static_cast<uint32_t>(bytes[offset + 1]) << 8) |
           static_cast<uint32_t>(bytes[offset + 2]);
}

size_t alignUp(const std::string& path, size_t value, size_t alignment) {
    if (value > std::numeric_limits<size_t>::max() - (alignment - 1)) {
        fail(path, "LE object layout is too large");
    }
    return (value + alignment - 1) & ~(alignment - 1);
}

bool isPowerOfTwo(uint32_t value) {
    return value != 0 && (value & (value - 1)) == 0;
}

void writePartial32(const std::string& path, uint8_t* image, size_t imageSize,
                    size_t pageOffset, uint32_t pageCapacity,
                    int16_t sourceOffset, uint32_t value,
                    uint32_t pageNumber, size_t recordOffset) {
    for (size_t byte = 0; byte < 4; ++byte) {
        const int64_t withinPage = static_cast<int64_t>(sourceOffset) +
                                   static_cast<int64_t>(byte);
        if (withinPage < 0 ||
            withinPage >= static_cast<int64_t>(pageCapacity)) {
            continue;
        }
        const size_t destination =
            pageOffset + static_cast<size_t>(withinPage);
        if (destination >= imageSize) {
            fail(path, "LE fixup page " + std::to_string(pageNumber) +
                           " record " + hexValue(recordOffset) +
                           " exceeds object image at " + hexValue(destination));
        }
        image[destination] = static_cast<uint8_t>(value >> (byte * 8));
    }
}

struct ObjectLayout {
    uint32_t size = 0;
    uint32_t declaredBase = 0;
    uint32_t pageMapIndex = 0;
    uint32_t pageCount = 0;
    size_t imageOffset = 0;
};

}  // namespace

LeImage::LeImage(const std::string& path) {
    try {
        load(path, 0, 0x1000);
    } catch (...) {
        release();
        throw;
    }
}

LeImage::LeImage(const std::string& path, uintptr_t preferred_base,
                 size_t object_alignment) {
    try {
        load(path, preferred_base, object_alignment);
    } catch (...) {
        release();
        throw;
    }
}

LeImage::~LeImage() {
    release();
}

void LeImage::release() noexcept {
    if (base_ != nullptr) {
        ::VirtualFree(base_, 0, MEM_RELEASE);
        base_ = nullptr;
    }
    size_ = 0;
}

void LeImage::load(const std::string& path, uintptr_t preferred_base,
                   size_t object_alignment) {
    const std::vector<uint8_t> file = readFile(path);
    requireRange(path, file, 0, kDosHeaderSize, "DOS header");
    if (file[0] != 'M' || file[1] != 'Z') {
        fail(path, "missing MZ DOS header");
    }
    const size_t header = static_cast<size_t>(read32(file, 0x3C));
    requireRange(path, file, header, kLeHeaderSize, "LE header");
    if (file[header] != 'L' || file[header + 1] != 'E' ||
        file[header + 2] != 0 || file[header + 3] != 0) {
        fail(path, "unsupported executable: expected little-endian LE");
    }
    if (read32(file, header + 0x04) != 0) {
        fail(path, "unsupported LE format level");
    }

    const uint32_t pageCount = read32(file, header + kLePageCount);
    const uint32_t pageSize = read32(file, header + kLePageSize);
    const uint32_t lastPageSize = read32(file, header + kLeLastPageSize);
    if (pageCount == 0 || !isPowerOfTwo(pageSize) ||
        pageSize > kMaximumPageSize || lastPageSize > pageSize) {
        fail(path, "invalid LE page layout");
    }
    if (read32(file, header + kLeImportModuleCount) != 0) {
        fail(path, "LE image has imports, which are unsupported");
    }

    const size_t objectTableOffset = static_cast<size_t>(
        read32(file, header + kLeObjectTable));
    const size_t objectCount = static_cast<size_t>(
        read32(file, header + kLeObjectCount));
    if (objectCount == 0 || objectCount > pageCount) {
        fail(path, "invalid LE object count");
    }
    if (objectTableOffset > std::numeric_limits<size_t>::max() - header ||
        objectCount > (std::numeric_limits<size_t>::max() - header -
                       objectTableOffset) / kObjectRecordSize) {
        fail(path, "LE object table is too large");
    }
    const size_t objectTable = header + objectTableOffset;
    requireRange(path, file, objectTable,
                 objectCount * kObjectRecordSize, "object table");

    std::vector<ObjectLayout> objects(objectCount);
    std::vector<bool> assignedPageSlot(pageCount);
    std::vector<bool> assignedPhysicalPage(pageCount + 1);
    size_t nextObjectOffset = 0;
    for (size_t index = 0; index < objectCount; ++index) {
        const size_t record = objectTable + index * kObjectRecordSize;
        ObjectLayout& object = objects[index];
        object.size = read32(file, record);
        object.declaredBase = read32(file, record + 4);
        object.pageMapIndex = read32(file, record + 12);
        object.pageCount = read32(file, record + 16);
        if (object.size == 0 || object.pageMapIndex == 0 ||
            object.pageCount == 0 ||
            object.pageMapIndex - 1 > pageCount ||
            object.pageCount > pageCount - (object.pageMapIndex - 1)) {
            fail(path, "invalid LE object " + std::to_string(index + 1) +
                           " page layout");
        }
        object.imageOffset = index == 0
                                 ? 0
                                 : alignUp(path, nextObjectOffset,
                                           object_alignment);
        if (object.imageOffset >
            std::numeric_limits<size_t>::max() - object.size) {
            fail(path, "LE object image is too large");
        }
        nextObjectOffset = object.imageOffset + object.size;
        for (uint32_t objectPage = 0; objectPage < object.pageCount;
             ++objectPage) {
            const size_t pageSlot = object.pageMapIndex - 1 + objectPage;
            if (assignedPageSlot[pageSlot]) {
                fail(path, "LE object pages overlap at page slot " +
                               std::to_string(pageSlot + 1));
            }
            assignedPageSlot[pageSlot] = true;
        }
    }
    if (std::find(assignedPageSlot.begin(), assignedPageSlot.end(), false) !=
        assignedPageSlot.end()) {
        fail(path, "LE page table contains unassigned pages");
    }
    const size_t imageSize = nextObjectOffset;
    const size_t mappedSize = alignUp(path, imageSize, kObjectAlignment);

    const size_t pageTableOffset = static_cast<size_t>(
        read32(file, header + kLePageTable));
    if (pageTableOffset > std::numeric_limits<size_t>::max() - header ||
        pageCount > (std::numeric_limits<size_t>::max() - header -
                     pageTableOffset) / 4) {
        fail(path, "LE page table is too large");
    }
    const size_t pageTable = header + pageTableOffset;
    requireRange(path, file, pageTable, static_cast<size_t>(pageCount) * 4,
                 "object page table");
    const size_t dataPages = static_cast<size_t>(
        read32(file, header + kLeDataPages));

    base_ = static_cast<uint8_t*>(::VirtualAlloc(
        preferred_base == 0 ? nullptr
                            : reinterpret_cast<void*>(preferred_base),
        mappedSize, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE));
    if (base_ == nullptr) {
        fail(path, "VirtualAlloc failed for " + hexValue(mappedSize) +
                       " bytes");
    }
    size_ = imageSize;
    uint8_t* const image = base_;

    std::vector<size_t> pageDestinations(pageCount + 1, 0);
    std::vector<uint32_t> pageCapacities(pageCount + 1, 0);
    std::vector<bool> pageDestinationSet(pageCount + 1);
    for (size_t index = 0; index < objects.size(); ++index) {
        const ObjectLayout& object = objects[index];
        for (uint32_t objectPage = 0; objectPage < object.pageCount;
             ++objectPage) {
            const size_t pageSlot =
                object.pageMapIndex - 1 + static_cast<size_t>(objectPage);
            const size_t pageTableEntry = pageTable + pageSlot * 4;
            const uint32_t physicalPage =
                readPageNumber(file, pageTableEntry);
            if (physicalPage == 0) {
                continue;
            }
            if (physicalPage > pageCount ||
                assignedPhysicalPage[physicalPage]) {
                fail(path, "invalid or duplicate LE physical page " +
                               std::to_string(physicalPage) +
                               " in object " + std::to_string(index + 1));
            }
            assignedPhysicalPage[physicalPage] = true;
            const size_t offsetWithinObject =
                static_cast<size_t>(objectPage) * pageSize;
            const size_t destination =
                object.imageOffset + offsetWithinObject;
            const size_t objectBytes =
                static_cast<size_t>(object.size) -
                std::min<size_t>(object.size, offsetWithinObject);
            const uint32_t capacity = static_cast<uint32_t>(
                std::min<size_t>(pageSize, objectBytes));
            pageDestinations[physicalPage] = destination;
            pageCapacities[physicalPage] = capacity;
            pageDestinationSet[physicalPage] = true;
            const uint32_t moduleBytes =
                physicalPage == pageCount
                    ? (lastPageSize == 0 ? pageSize : lastPageSize)
                    : pageSize;
            const uint32_t bytesOnPage = std::min(capacity, moduleBytes);
            if (bytesOnPage == 0) {
                continue;
            }
            const uint64_t source64 =
                static_cast<uint64_t>(dataPages) +
                (static_cast<uint64_t>(physicalPage) - 1) * pageSize;
            if (source64 > std::numeric_limits<size_t>::max()) {
                fail(path, "LE object data page offset overflow");
            }
            const size_t source = static_cast<size_t>(source64);
            requireRange(path, file, source, bytesOnPage,
                         "object data page");
            if (destination > imageSize ||
                bytesOnPage > imageSize - destination) {
                fail(path, "LE object page exceeds mapped image");
            }
            std::copy_n(file.begin() + source, bytesOnPage,
                        image + destination);
        }
    }

    const size_t fixupPageTableOffset = static_cast<size_t>(
        read32(file, header + kLeFixupPageTable));
    const size_t fixupRecordTableOffset = static_cast<size_t>(
        read32(file, header + kLeFixupRecordTable));
    if (fixupPageTableOffset > std::numeric_limits<size_t>::max() - header ||
        fixupRecordTableOffset > std::numeric_limits<size_t>::max() - header) {
        fail(path, "LE fixup table offset overflow");
    }
    const size_t fixupPageTable = header + fixupPageTableOffset;
    const size_t fixupRecords = header + fixupRecordTableOffset;
    if (pageCount >
        (std::numeric_limits<size_t>::max() / 4) - 1) {
        fail(path, "LE fixup page table is too large");
    }
    const size_t fixupPageTableBytes =
        (static_cast<size_t>(pageCount) + 1) * 4;
    requireRange(path, file, fixupPageTable, fixupPageTableBytes,
                 "fixup page table");
    if (fixupRecords > file.size()) {
        fail(path, "LE fixup record table outside file");
    }

    std::vector<int16_t> sourceOffsets;
    sourceOffsets.reserve(256);
    for (uint32_t pageNumber = 1; pageNumber <= pageCount; ++pageNumber) {
        const size_t start = static_cast<size_t>(
            read32(file, fixupPageTable +
                             static_cast<size_t>(pageNumber - 1) * 4));
        const size_t end = static_cast<size_t>(
            read32(file, fixupPageTable +
                             static_cast<size_t>(pageNumber) * 4));
        if (end < start) {
            fail(path, "invalid LE fixup range for page " +
                           std::to_string(pageNumber));
        }
        if (start == end) {
            continue;
        }
        if (!pageDestinationSet[pageNumber]) {
            fail(path, "LE fixup page " + std::to_string(pageNumber) +
                           " has no mapped object page");
        }
        if (start > file.size() - fixupRecords ||
            end - start > file.size() - fixupRecords - start) {
            fail(path, "LE fixup records for page " +
                           std::to_string(pageNumber) +
                           " are outside file");
        }
        const size_t pageOffset = pageDestinations[pageNumber];
        const uint32_t pageCapacity = pageCapacities[pageNumber];
        size_t recordOffset = start;
        while (recordOffset < end) {
            const size_t recordStart = recordOffset;
            if (recordOffset > std::numeric_limits<size_t>::max() - 2) {
                fail(path, "LE fixup record offset overflow");
            }
            size_t cursor = fixupRecords + recordOffset;
            if (cursor >= fixupRecords + end) {
                fail(path, "truncated LE fixup record at page " +
                               std::to_string(pageNumber) + " record " +
                               hexValue(recordStart));
            }
            const uint8_t source = file[cursor++];
            if (cursor >= fixupRecords + end) {
                fail(path, "truncated LE fixup flags at page " +
                               std::to_string(pageNumber) + " record " +
                               hexValue(recordStart));
            }
            const uint8_t flags = file[cursor++];
            const uint8_t sourceKind = source & kSourceTypeMask;
            const bool hasSourceList = (source & kSourceListFlag) != 0;
            if (sourceKind != kSource32BitOffset &&
                sourceKind != kSource32BitRelative) {
                fail(path, "unsupported LE fixup source type " +
                               std::to_string(sourceKind) + " at page " +
                               std::to_string(pageNumber) + " record " +
                               hexValue(recordStart));
            }
            if ((source & ~(kSourceTypeMask | kSourceListFlag)) != 0) {
                fail(path, "unsupported LE fixup source flags at page " +
                               std::to_string(pageNumber) + " record " +
                               hexValue(recordStart));
            }
            if ((flags & kTargetTypeMask) != kTargetInternal ||
                (flags & ~(kTargetTypeMask | kTargetAdditive |
                           kTarget32BitOffset | kTarget32BitAdditive |
                           kTarget16BitObject)) != 0) {
                fail(path, "unsupported LE non-internal target flags at page " +
                               std::to_string(pageNumber) + " record " +
                               hexValue(recordStart));
            }

            sourceOffsets.clear();
            uint8_t sourceCount = 1;
            if (hasSourceList) {
                if (cursor >= fixupRecords + end) {
                    fail(path, "truncated LE source list count at page " +
                                   std::to_string(pageNumber) + " record " +
                                   hexValue(recordStart));
                }
                sourceCount = file[cursor++];
                if (sourceCount == 0) {
                    fail(path, "empty LE source list at page " +
                                   std::to_string(pageNumber) + " record " +
                                   hexValue(recordStart));
                }
            } else {
                if (cursor + 2 > fixupRecords + end) {
                    fail(path, "truncated LE source offset at page " +
                                   std::to_string(pageNumber) + " record " +
                                   hexValue(recordStart));
                }
                sourceOffsets.push_back(
                    static_cast<int16_t>(read16(file, cursor)));
                cursor += 2;
            }

            uint32_t objectNumber = 0;
            if ((flags & kTarget16BitObject) != 0) {
                if (cursor + 2 > fixupRecords + end) {
                    fail(path, "truncated LE target object at page " +
                                   std::to_string(pageNumber) + " record " +
                                   hexValue(recordStart));
                }
                objectNumber = read16(file, cursor);
                cursor += 2;
            } else {
                if (cursor + 1 > fixupRecords + end) {
                    fail(path, "truncated LE target object at page " +
                                   std::to_string(pageNumber) + " record " +
                                   hexValue(recordStart));
                }
                objectNumber = file[cursor++];
            }
            if (objectNumber == 0 || objectNumber > objects.size()) {
                fail(path, "invalid LE target object " +
                               std::to_string(objectNumber) + " at page " +
                               std::to_string(pageNumber) + " record " +
                               hexValue(recordStart));
            }

            uint32_t targetOffset = 0;
            if ((flags & kTarget32BitOffset) != 0) {
                if (cursor + 4 > fixupRecords + end) {
                    fail(path, "truncated LE 32-bit target offset at page " +
                                   std::to_string(pageNumber) + " record " +
                                   hexValue(recordStart));
                }
                targetOffset = read32(file, cursor);
                cursor += 4;
            } else {
                if (cursor + 2 > fixupRecords + end) {
                    fail(path, "truncated LE 16-bit target offset at page " +
                                   std::to_string(pageNumber) + " record " +
                                   hexValue(recordStart));
                }
                targetOffset = read16(file, cursor);
                cursor += 2;
            }
            uint32_t additive = 0;
            if ((flags & kTargetAdditive) != 0) {
                if ((flags & kTarget32BitAdditive) != 0) {
                    if (cursor + 4 > fixupRecords + end) {
                        fail(path, "truncated LE 32-bit additive at page " +
                                       std::to_string(pageNumber) + " record " +
                                       hexValue(recordStart));
                    }
                    additive = read32(file, cursor);
                    cursor += 4;
                } else {
                    if (cursor + 2 > fixupRecords + end) {
                        fail(path, "truncated LE 16-bit additive at page " +
                                       std::to_string(pageNumber) + " record " +
                                       hexValue(recordStart));
                    }
                    additive = read16(file, cursor);
                    cursor += 2;
                }
            }
            if (hasSourceList) {
                if (cursor + 2 * static_cast<size_t>(sourceCount) >
                    fixupRecords + end) {
                    fail(path, "truncated LE source list at page " +
                                   std::to_string(pageNumber) + " record " +
                                   hexValue(recordStart));
                }
                sourceOffsets.reserve(sourceCount);
                for (uint8_t i = 0; i < sourceCount; ++i) {
                    sourceOffsets.push_back(
                        static_cast<int16_t>(read16(file, cursor)));
                    cursor += 2;
                }
            }
            if (cursor > fixupRecords + end) {
                fail(path, "LE fixup record overruns page " +
                               std::to_string(pageNumber) + " at record " +
                               hexValue(recordStart));
            }
            recordOffset = cursor - fixupRecords;

            const ObjectLayout& targetObject = objects[objectNumber - 1];
            const uint64_t targetAddress64 =
                static_cast<uint64_t>(reinterpret_cast<uintptr_t>(base_)) +
                targetObject.imageOffset + targetObject.declaredBase +
                targetOffset + additive;
            if (targetAddress64 > std::numeric_limits<uint32_t>::max()) {
                fail(path, "LE fixup target address exceeds 32 bits at page " +
                               std::to_string(pageNumber) + " record " +
                               hexValue(recordStart));
            }
            const uint32_t targetAddress =
                static_cast<uint32_t>(targetAddress64);
            for (const int16_t sourceOffset : sourceOffsets) {
                uint32_t value = targetAddress;
                if (sourceKind == kSource32BitRelative) {
                    const int64_t sourceAddress64 =
                        static_cast<int64_t>(
                            reinterpret_cast<uintptr_t>(base_) + pageOffset) +
                        static_cast<int64_t>(sourceOffset);
                    if (sourceAddress64 < 0 ||
                        sourceAddress64 >
                            static_cast<int64_t>(
                                std::numeric_limits<uint32_t>::max() - 4)) {
                        fail(path,
                             "LE relative fixup source address exceeds 32 bits at page " +
                                 std::to_string(pageNumber) + " record " +
                                 hexValue(recordStart));
                    }
                    const uint32_t sourceAddress =
                        static_cast<uint32_t>(sourceAddress64);
                    value = targetAddress - (sourceAddress + 4);
                }
                writePartial32(path, image, imageSize, pageOffset, pageCapacity,
                               sourceOffset, value, pageNumber, recordStart);
            }
        }
        if (recordOffset != end) {
            fail(path, "LE fixup records for page " +
                           std::to_string(pageNumber) +
                           " did not end on a record boundary");
        }
    }

    ::FlushInstructionCache(::GetCurrentProcess(), base_, mappedSize);
}

#else

LeImage::LeImage(const std::string&) {
    throw std::runtime_error("VxD playback requires 32-bit Windows");
}

LeImage::LeImage(const std::string&, uintptr_t, size_t) {
    throw std::runtime_error("VxD playback requires 32-bit Windows");
}

LeImage::~LeImage() = default;

void LeImage::load(const std::string&, uintptr_t, size_t) {}

void LeImage::release() noexcept {}

#endif

}  // namespace sxg
