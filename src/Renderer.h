#pragma once

#include "Config.h"

#include <d3d11.h>
#include <dxgi1_6.h>
#include <wrl/client.h>
#include <Windows.h>

class Renderer {
public:
    void Initialize(HWND hwnd, int width, int height);
    void Resize(int width, int height);
    void Render(ID3D11Texture2D* source, float scanPos, const Config& cfg);
    ID3D11Device* Device() const { return device_.Get(); }

private:
    struct ShaderParams {
        float scanPos;
        float thickness;
        float intensity;
        float padding;
    };

    void CreateShaders();
    void CreateScreenQuad();
    void CreateBackbufferResources();

    HWND hwnd_ = nullptr;
    int width_ = 0;
    int height_ = 0;

    Microsoft::WRL::ComPtr<ID3D11Device> device_;
    Microsoft::WRL::ComPtr<ID3D11DeviceContext> context_;
    Microsoft::WRL::ComPtr<IDXGISwapChain> swapChain_;
    Microsoft::WRL::ComPtr<ID3D11RenderTargetView> backbufferRTV_;

    Microsoft::WRL::ComPtr<ID3D11VertexShader> vs_;
    Microsoft::WRL::ComPtr<ID3D11PixelShader> ps_;
    Microsoft::WRL::ComPtr<ID3D11InputLayout> inputLayout_;
    Microsoft::WRL::ComPtr<ID3D11Buffer> vertexBuffer_;
    Microsoft::WRL::ComPtr<ID3D11Buffer> constantBuffer_;
    Microsoft::WRL::ComPtr<ID3D11SamplerState> sampler_;
};
