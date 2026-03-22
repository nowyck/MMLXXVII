#include "App.h"

#include <Windows.h>
#include <filesystem>
#include <memory>

void App::Run() {
    const auto configPath = std::filesystem::current_path() / L"config" / L"config.ini";
    config_ = LoadConfig(configPath.wstring());

    const int screenWidth = config_.width > 0 ? config_.width : GetSystemMetrics(SM_CXSCREEN);
    const int screenHeight = config_.height > 0 ? config_.height : GetSystemMetrics(SM_CYSCREEN);

    window_.Create(L"MotionSync Standalone", screenWidth, screenHeight, config_.clickThrough);
    renderer_.Initialize(window_.Handle(), screenWidth, screenHeight);
    capture_.Initialize(renderer_.Device(), config_.targetOutput);

    while (window_.PumpMessages()) {
        const float dt = timer_.Tick();
        scanPos_ += dt * config_.speed;
        while (scanPos_ > 1.0f) {
            scanPos_ -= 1.0f;
        }

        ID3D11Texture2D* frame = nullptr;
        if (capture_.AcquireNextFrame(&frame)) {
            renderer_.Render(frame, scanPos_, config_);
            frame->Release();
        } else {
            Sleep(1);
        }

        if (GetAsyncKeyState(VK_ESCAPE) & 1) {
            PostQuitMessage(0);
        }
    }
}
