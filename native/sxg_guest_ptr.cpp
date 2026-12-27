#include "sxg_guest_ptr.h"

#include <atomic>
#include <cstddef>
#include <cstdint>
#include <mutex>

namespace {

constexpr size_t kMaxTokens = 65536u;
std::atomic<const void*> g_tokens[kMaxTokens];
std::atomic<size_t> g_token_count{0};
std::mutex g_token_mutex;

}  // namespace

extern "C" uint32_t sxg_pointer_token_encode(const void* pointer) {
    if (pointer == nullptr) {
        return 0;
    }
    const uintptr_t value = reinterpret_cast<uintptr_t>(pointer);
    if (value >= SXG_POINTER_TOKEN_BASE && value < SXG_POINTER_TOKEN_LIMIT) {
        return static_cast<uint32_t>(value);
    }
    std::lock_guard<std::mutex> lock(g_token_mutex);
    const size_t count = g_token_count.load(std::memory_order_relaxed);
    for (size_t i = 0; i < count; ++i) {
        if (g_tokens[i].load(std::memory_order_relaxed) == pointer) {
            return SXG_POINTER_TOKEN_BASE + static_cast<uint32_t>(i);
        }
    }
    if (count >= kMaxTokens) {
        return 0;
    }
    g_tokens[count].store(pointer, std::memory_order_relaxed);
    g_token_count.store(count + 1, std::memory_order_release);
    return SXG_POINTER_TOKEN_BASE + static_cast<uint32_t>(count);
}

extern "C" void* sxg_pointer_token_decode(uint32_t token) {
    if (token < SXG_POINTER_TOKEN_BASE || token >= SXG_POINTER_TOKEN_LIMIT) {
        return nullptr;
    }
    const size_t index = static_cast<size_t>(token - SXG_POINTER_TOKEN_BASE);
    if (index >= g_token_count.load(std::memory_order_acquire)) {
        return nullptr;
    }
    return const_cast<void*>(g_tokens[index].load(std::memory_order_relaxed));
}
