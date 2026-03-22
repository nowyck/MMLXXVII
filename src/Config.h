#pragma once

#include <string>

struct Config {
    enum class Backend {
        DesktopDuplication,
        Wgc
    };

    float thickness = 0.12f;
    float intensity = 0.90f;
    float speed = 1.00f;
    bool vsync = false;
    bool clickThrough = true;
    int targetOutput = 0;
    int width = 0;   // 0 = auto
    int height = 0;  // 0 = auto
    Backend backend = Backend::Wgc;
};

Config LoadConfig(const std::wstring& path);
