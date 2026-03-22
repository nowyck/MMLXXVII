#pragma once

#include "Config.h"
#include "D3DHelpers.h"

#include <d3d11.h>
#include <dxgi1_6.h>
#include <wrl/client.h>
#include <Windows.h>
#include <type_traits>

class Renderer {
public:
    void Initialize(HWND hwnd, int width, int height);
    void Resize(int width, int height);
    template <typename UiFn, typename UiRenderFn>
    void Render(ID3D11Texture2D* source, float scanPos, const Config& cfg, UiFn uiFn, UiRenderFn uiRenderFn);
    ID3D11Device* Device() const { return device_.Get(); }
    ID3D11DeviceContext* Context() const { return context_.Get(); }

private:
    struct Vertex {
        float x, y, z;
        float u, v;
    };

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

// Template definition in header for inline instantiation
template <typename UiFn, typename UiRenderFn>
void Renderer::Render(ID3D11Texture2D* source, float scanPos, const Config& cfg, UiFn uiFn, UiRenderFn uiRenderFn) {
    if (!source) {
        return;
    }

    Microsoft::WRL::ComPtr<ID3D11ShaderResourceView> srv;
    ThrowIfFailed(device_->CreateShaderResourceView(source, nullptr, &srv), "CreateShaderResourceView source");

    D3D11_MAPPED_SUBRESOURCE mapped{};
    ThrowIfFailed(context_->Map(constantBuffer_.Get(), 0, D3D11_MAP_WRITE_DISCARD, 0, &mapped), "Map constant");
    auto* params = reinterpret_cast<ShaderParams*>(mapped.pData);
    params->scanPos = scanPos;
    params->thickness = cfg.thickness;
    params->intensity = cfg.intensity;
    params->padding = 0.0f;
    context_->Unmap(constantBuffer_.Get(), 0);

    const float clear[4] = {0, 0, 0, 1};
    context_->OMSetRenderTargets(1, backbufferRTV_.GetAddressOf(), nullptr);
    context_->ClearRenderTargetView(backbufferRTV_.Get(), clear);

    D3D11_VIEWPORT viewport{};
    viewport.Width = static_cast<float>(width_);
    viewport.Height = static_cast<float>(height_);
    viewport.MinDepth = 0.0f;
    viewport.MaxDepth = 1.0f;
    context_->RSSetViewports(1, &viewport);

    const UINT stride = sizeof(Vertex);
    const UINT offset = 0;
    context_->IASetInputLayout(inputLayout_.Get());
    context_->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
    context_->IASetVertexBuffers(0, 1, vertexBuffer_.GetAddressOf(), &stride, &offset);

    context_->VSSetShader(vs_.Get(), nullptr, 0);
    context_->PSSetShader(ps_.Get(), nullptr, 0);
    context_->PSSetSamplers(0, 1, sampler_.GetAddressOf());
    context_->PSSetShaderResources(0, 1, srv.GetAddressOf());
    context_->PSSetConstantBuffers(0, 1, constantBuffer_.GetAddressOf());

    context_->Draw(6, 0);

    ID3D11ShaderResourceView* nullSRV[] = {nullptr};
    context_->PSSetShaderResources(0, 1, nullSRV);

    if constexpr (!std::is_same_v<UiFn, std::nullptr_t>) {
        uiFn();
    }
    if constexpr (!std::is_same_v<UiRenderFn, std::nullptr_t>) {
        uiRenderFn();
    }

    swapChain_->Present(cfg.vsync ? 1 : 0, 0);
}
