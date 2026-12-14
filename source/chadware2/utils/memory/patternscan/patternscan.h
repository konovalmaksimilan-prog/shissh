#pragma once

#include <atomic>
#include <cstddef>
#include <cstdint>
#include <string>

namespace M
{
    // Avoid relying on the C runtime's per thread initialization of local statics.
    // Only one thread performs the lookup. Other threads return nullptr until the
    // result is stored. Failed lookups are not retried.
    template <typename Resolver>
    auto ResolveCached(Resolver resolver)
    {
        using Pointer = decltype(resolver());
        static constinit std::atomic<Pointer> cached{nullptr};
        static constinit std::atomic_bool attempted{false};

        if (!attempted.load(std::memory_order_acquire) && !attempted.exchange(true, std::memory_order_acq_rel))
            cached.store(resolver(), std::memory_order_release);

        return cached.load(std::memory_order_acquire);
    }

    std::uint8_t* FindPattern(const char* moduleName, const std::string& byteSequence);
    std::uint8_t* scan(const char* moduleName, const char* pattern);
    std::uint8_t* scan_absolute(const char* moduleName, const char* pattern, int preOffset = 0, int postOffset = 0);

    template <typename T = std::uint8_t>
    T* GetAbsoluteAddress(T* relativeAddress, int preOffset = 0, int postOffset = 0)
    {
        if (!relativeAddress)
            return nullptr;

        relativeAddress += preOffset;
        relativeAddress += sizeof(std::int32_t) + *reinterpret_cast<std::int32_t*>(relativeAddress);
        relativeAddress += postOffset;
        return relativeAddress;
    }
}
