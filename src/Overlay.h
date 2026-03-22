#pragma once

#include "Config.h"

#include <d3d11.h>
#include <string>

// Lightweight Dear ImGui wrapper for the MotionSync overlay.
class Overlay {
public:
    void Initialize(HWND hwnd, ID3D11Device* device, ID3D11DeviceContext* context, Config* config);
    void Shutdown();

    void NewFrame();
    void UpdateStats(float dtSeconds, bool capturedFrame, float renderFps, float presentMs, const std::string& backendName);
    void DrawUI();
    void Render();

    bool Visible() const { return visible_; }
    void Toggle() { visible_ = !visible_; }

private:
    float EstimateClarity(const Config& cfg) const;
    void ApplyPresetSoft();
    void ApplyPresetBalanced();
    void ApplyPresetCompetitive();

    HWND hwnd_ = nullptr;
    ID3D11Device* device_ = nullptr;
    ID3D11DeviceContext* context_ = nullptr;
    Config* config_ = nullptr; // non-owning

    bool visible_ = false;

    // rolling stats
    float captureCounter_ = 0.0f;
    int captureFrames_ = 0;
    float captureFps_ = 0.0f;
    float renderFps_ = 0.0f;
    float presentMs_ = 0.0f;
    std::string backendName_ = "desktop_duplication";
};
