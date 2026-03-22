#pragma once

#include "CaptureManager.h"
#include "Config.h"
#include "Overlay.h"
#include "Renderer.h"
#include "Timer.h"
#include "Win32Window.h"

class App {
public:
    void Run();

private:
    Config config_{};
    Win32Window window_{};
    Renderer renderer_{};
    CaptureManager capture_{};
    Overlay overlay_{};
    Timer timer_{};
    float scanPos_ = 0.0f;
};
