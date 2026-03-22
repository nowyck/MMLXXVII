#include "Config.h"

#include <Windows.h>
#include <algorithm>
#include <cwctype>

namespace {
float ReadFloat(const wchar_t* section, const wchar_t* key, float fallback, const std::wstring& path) {
    wchar_t buffer[64] = {};
    const auto fallbackText = std::to_wstring(fallback);
    GetPrivateProfileStringW(section, key, fallbackText.c_str(), buffer, static_cast<DWORD>(std::size(buffer)), path.c_str());
    return static_cast<float>(_wtof(buffer));
}

int ReadInt(const wchar_t* section, const wchar_t* key, int fallback, const std::wstring& path) {
    return GetPrivateProfileIntW(section, key, fallback, path.c_str());
}

Config::Backend ParseBackend(const std::wstring& value) {
    std::wstring lower = value;
    std::transform(lower.begin(), lower.end(), lower.begin(), [](wchar_t c) { return static_cast<wchar_t>(std::towlower(c)); });
    if (lower == L"wgc" || lower == L"windows_graphics_capture") {
        return Config::Backend::Wgc;
    }
    return Config::Backend::DesktopDuplication;
}
}

Config LoadConfig(const std::wstring& path) {
    Config cfg;
    cfg.thickness = ReadFloat(L"motion", L"thickness", cfg.thickness, path);
    cfg.intensity = ReadFloat(L"motion", L"intensity", cfg.intensity, path);
    cfg.speed = ReadFloat(L"motion", L"speed", cfg.speed, path);
    cfg.vsync = ReadInt(L"app", L"vsync", cfg.vsync ? 1 : 0, path) != 0;
    cfg.clickThrough = ReadInt(L"app", L"click_through", cfg.clickThrough ? 1 : 0, path) != 0;
    cfg.targetOutput = ReadInt(L"capture", L"output", cfg.targetOutput, path);
    cfg.width = ReadInt(L"window", L"width", cfg.width, path);
    cfg.height = ReadInt(L"window", L"height", cfg.height, path);

    wchar_t backendBuf[64] = {};
    GetPrivateProfileStringW(L"capture", L"backend", L"wgc", backendBuf, static_cast<DWORD>(std::size(backendBuf)), path.c_str());
    cfg.backend = ParseBackend(backendBuf);
    return cfg;
}
