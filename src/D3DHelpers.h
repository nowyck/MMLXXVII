#pragma once

#include <stdexcept>
#include <string>
#include <Windows.h>

inline void ThrowIfFailed(HRESULT hr, const char* what) {
    if (FAILED(hr)) {
        throw std::runtime_error(std::string(what) + " failed. HRESULT=" + std::to_string(static_cast<unsigned long>(hr)));
    }
}
