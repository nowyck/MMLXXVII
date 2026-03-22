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
    std::filesystem::create_directories(L"logs");

    renderer_.Initialize(window_.Handle(), screenWidth, screenHeight);
    overlay_.Initialize(window_.Handle(), renderer_.Device(), renderer_.Context(), &config_);
    capture_.Initialize(renderer_.Device(), config_);

    float presentMs = 0.0f;
    float renderFps = 0.0f;

    while (window_.PumpMessages()) {
        const float dt = timer_.Tick();
        scanPos_ += dt * config_.speed;
        while (scanPos_ > 1.0f) {
            scanPos_ -= 1.0f;
        }

        bool toggleOverlay = (GetAsyncKeyState(VK_INSERT) & 1) != 0;
        if (toggleOverlay) {
            overlay_.Toggle();
        }

        overlay_.NewFrame();

        ID3D11Texture2D* frame = nullptr;
        const bool gotFrame = capture_.AcquireNextFrame(&frame);
        if (gotFrame) {
            if (overlay_.Visible()) {
                renderer_.Render(frame, scanPos_, config_, [&]() { overlay_.DrawUI(); }, [&]() { overlay_.Render(); });
            } else {
                renderer_.Render(frame, scanPos_, config_, nullptr, nullptr);
            }
            frame->Release();
            renderFps = (dt > 0.0f) ? 1.0f / dt : renderFps;
            presentMs = dt * 1000.0f;
        } else {
            Sleep(1);
        }

        overlay_.UpdateStats(dt, gotFrame, renderFps, presentMs, capture_.ActiveBackendName());

        if (GetAsyncKeyState(VK_ESCAPE) & 1) {
            PostQuitMessage(0);
        }
    }

    overlay_.Shutdown();
}
