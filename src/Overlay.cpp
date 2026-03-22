#include "Overlay.h"

#include <algorithm>
#include <cmath>
#include <imgui.h>
#include <backends/imgui_impl_dx11.h>
#include <backends/imgui_impl_win32.h>

void Overlay::Initialize(HWND hwnd, ID3D11Device* device, ID3D11DeviceContext* context, Config* config) {
    hwnd_ = hwnd;
    device_ = device;
    context_ = context;
    config_ = config;

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO();
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;

    ImGui::StyleColorsDark();

    ImGui_ImplWin32_Init(hwnd_);
    ImGui_ImplDX11_Init(device_, context_);
}

void Overlay::Shutdown() {
    ImGui_ImplDX11_Shutdown();
    ImGui_ImplWin32_Shutdown();
    ImGui::DestroyContext();
}

void Overlay::NewFrame() {
    ImGui_ImplDX11_NewFrame();
    ImGui_ImplWin32_NewFrame();
    ImGui::NewFrame();
}

void Overlay::UpdateStats(float dtSeconds, bool capturedFrame, float renderFps, float presentMs, const std::string& backendName) {
    captureCounter_ += dtSeconds;
    if (capturedFrame) {
        captureFrames_++;
    }
    // refresh capture FPS twice per second for stability
    if (captureCounter_ >= 0.5f) {
        captureFps_ = (captureCounter_ > 0.0f) ? static_cast<float>(captureFrames_) / captureCounter_ : 0.0f;
        captureFrames_ = 0;
        captureCounter_ = 0.0f;
    }

    renderFps_ = renderFps;
    presentMs_ = presentMs;
    backendName_ = backendName;
}

float Overlay::EstimateClarity(const Config& cfg) const {
    // Simple heuristic: higher intensity and thinner bands give better clarity, speed near 1 is optimal.
    const float thicknessScore = 1.0f - cfg.thickness;         // thinner is better
    const float intensityScore = cfg.intensity;                // darker band helps clarity
    const float speedScore = 1.0f - std::abs(cfg.speed - 1.0f) * 0.5f; // penalize speeds far from 1x
    float score = thicknessScore * 0.45f + intensityScore * 0.35f + speedScore * 0.20f;
    score = std::clamp(score, 0.0f, 1.0f);
    return score * 100.0f; // percentage
}

void Overlay::ApplyPresetSoft() {
    if (!config_) return;
    config_->thickness = 0.16f;
    config_->intensity = 0.82f;
    config_->speed = 0.95f;
}

void Overlay::ApplyPresetBalanced() {
    if (!config_) return;
    config_->thickness = 0.13f;
    config_->intensity = 0.88f;
    config_->speed = 1.0f;
}

void Overlay::ApplyPresetCompetitive() {
    if (!config_) return;
    config_->thickness = 0.10f;
    config_->intensity = 0.93f;
    config_->speed = 1.05f;
}

void Overlay::DrawUI() {
    if (!visible_ || !config_) {
        return;
    }

    ImGui::SetNextWindowPos(ImVec2(12, 12), ImGuiCond_FirstUseEver);
    ImGui::SetNextWindowBgAlpha(0.92f);
    if (ImGui::Begin("MotionSync Overlay", &visible_, ImGuiWindowFlags_AlwaysAutoResize)) {
        ImGui::Text("Backend: %s", backendName_.c_str());
        ImGui::Text("Capture FPS: %.1f", captureFps_);
        ImGui::Text("Render FPS:  %.1f", renderFps_);
        ImGui::Text("Present:     %.2f ms", presentMs_);

        const float clarity = EstimateClarity(*config_);
        ImGui::Separator();
        ImGui::Text("Clarity (est.): %.0f / 100", clarity);
        ImGui::TextDisabled("Estimate only; depends on display & game.");

        ImGui::Separator();
        if (ImGui::Button("Preset: Soft")) { ApplyPresetSoft(); }
        ImGui::SameLine();
        if (ImGui::Button("Preset: Balanced")) { ApplyPresetBalanced(); }
        ImGui::SameLine();
        if (ImGui::Button("Preset: Competitive")) { ApplyPresetCompetitive(); }

        ImGui::Separator();
        ImGui::Checkbox("VSync", reinterpret_cast<bool*>(&config_->vsync));
        ImGui::SliderFloat("Thickness", &config_->thickness, 0.05f, 0.25f, "%.3f");
        ImGui::SliderFloat("Intensity", &config_->intensity, 0.70f, 1.00f, "%.3f");
        ImGui::SliderFloat("Speed", &config_->speed, 0.80f, 1.20f, "%.3f");
    }
    ImGui::End();
}

void Overlay::Render() {
    if (!visible_) {
        return;
    }
    ImGui::Render();
    ImGui_ImplDX11_RenderDrawData(ImGui::GetDrawData());
}
