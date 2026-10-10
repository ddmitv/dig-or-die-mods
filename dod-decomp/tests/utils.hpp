#pragma once

#include <cstdint>
#include <type_traits>
#include <random>
#include <limits>

class LibraryBase {
    uintptr_t base;

    class [[nodiscard]] DeduceProc {
        uintptr_t addr;

        explicit DeduceProc(const uintptr_t addr) noexcept : addr{addr} {}
        friend class LibraryBase;
    public:
        template<class T>
        operator T() const noexcept {
            static_assert(std::is_pointer_v<T> && std::is_function_v<std::remove_pointer_t<T>>);
            return reinterpret_cast<T>(addr);
        }
    };
    class [[nodiscard]] DeduceVar {
        uintptr_t addr;

        explicit DeduceVar(const uintptr_t addr) noexcept : addr{addr} {}
        friend class LibraryBase;
    public:
        template<class T>
        operator T() const noexcept {
            static_assert(std::is_pointer_v<T>);
            return reinterpret_cast<T>(addr);
        }
    };

public:
    explicit LibraryBase(const void* const ptr) noexcept : base{reinterpret_cast<uintptr_t>(ptr)} {}

    DeduceProc proc_at(const uintptr_t rva) const noexcept {
        return DeduceProc(base + rva);
    }
    DeduceVar var_at(const uintptr_t rva) const noexcept {
        return DeduceVar(base + rva);
    }
};

class LibraryHandle {
    HMODULE handle;
public:
    LibraryHandle(const HMODULE handle) noexcept : handle{handle} {}
    ~LibraryHandle() noexcept { ::FreeLibrary(handle); }

    operator HMODULE() const noexcept { return handle; }
    [[nodiscard]] HMODULE get() const noexcept { return handle; }
};

inline DWORD PrintLastWinapiErr(const wchar_t* const contextMsg) {
    const DWORD errorCode = GetLastError();
    LPWSTR msgBuffer = nullptr;

    const size_t size = FormatMessageW(
        FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS,
        nullptr,
        errorCode,
        MAKELANGID(LANG_ENGLISH, SUBLANG_ENGLISH_US),
        reinterpret_cast<LPWSTR>(&msgBuffer),
        0,
        nullptr
    );
    if (size > 0) {
        (void)std::fwprintf(stderr, L"%s failed. Error %lu: %s", contextMsg, errorCode, msgBuffer);
        LocalFree(msgBuffer);
    } else {
        (void)std::fwprintf(stderr, L"%s failed with code %lu", contextMsg, errorCode);
    }
    return errorCode;
}

template<typename T, typename Engine>
T RandomInt(Engine& eng, T min, T max) noexcept {
    std::uniform_int_distribution<T> dist(min, max);
    return dist(eng);
}
template<typename T, typename Engine>
T RandomInt(Engine& eng) noexcept {
    if constexpr (std::is_same_v<T, uint8_t>) {
        return eng() & 0xFF;
    } else {
        std::uniform_int_distribution<T> dist(std::numeric_limits<T>::min(), std::numeric_limits<T>::max());
        return dist(eng);
    }
}
template<typename T, typename Engine>
T RandomFloat(Engine& eng, T min, T max) noexcept {
    std::uniform_real_distribution<T> dist(min, max);
    return dist(eng);
}
