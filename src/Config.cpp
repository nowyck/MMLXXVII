#include "Config.h"

#include <Windows.h>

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
    return cfg;
}
