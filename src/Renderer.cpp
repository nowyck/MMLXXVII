#include "Renderer.h"
#include "D3DHelpers.h"

#include <d3dcompiler.h>
#include <array>
#include <filesystem>

using Microsoft::WRL::ComPtr;

namespace {
struct Vertex {
    float x, y, z;
    float u, v;
};
}

void Renderer::Initialize(HWND hwnd, int width, int height) {
    hwnd_ = hwnd;
    width_ = width;
    height_ = height;

    DXGI_SWAP_CHAIN_DESC scd{};
    scd.BufferDesc.Width = static_cast<UINT>(width);
    scd.BufferDesc.Height = static_cast<UINT>(height);
    scd.BufferDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
    scd.SampleDesc.Count = 1;
    scd.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
    scd.BufferCount = 2;
    scd.OutputWindow = hwnd;
    scd.Windowed = TRUE;
    scd.SwapEffect = DXGI_SWAP_EFFECT_DISCARD;

    UINT flags = D3D11_CREATE_DEVICE_BGRA_SUPPORT;
#if defined(_DEBUG)
    flags |= D3D11_CREATE_DEVICE_DEBUG;
#endif

    D3D_FEATURE_LEVEL level = D3D_FEATURE_LEVEL_11_0;
    ThrowIfFailed(
        D3D11CreateDeviceAndSwapChain(
            nullptr,
            D3D_DRIVER_TYPE_HARDWARE,
            nullptr,
            flags,
            &level,
            1,
            D3D11_SDK_VERSION,
            &scd,
            &swapChain_,
            &device_,
            nullptr,
            &context_),
        "D3D11CreateDeviceAndSwapChain");

    CreateBackbufferResources();
    CreateShaders();
    CreateScreenQuad();

    D3D11_SAMPLER_DESC sdesc{};
    sdesc.Filter = D3D11_FILTER_MIN_MAG_MIP_LINEAR;
    sdesc.AddressU = D3D11_TEXTURE_ADDRESS_CLAMP;
    sdesc.AddressV = D3D11_TEXTURE_ADDRESS_CLAMP;
    sdesc.AddressW = D3D11_TEXTURE_ADDRESS_CLAMP;
    ThrowIfFailed(device_->CreateSamplerState(&sdesc, &sampler_), "CreateSamplerState");

    D3D11_BUFFER_DESC cbd{};
    cbd.ByteWidth = sizeof(ShaderParams);
    cbd.Usage = D3D11_USAGE_DYNAMIC;
    cbd.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
    cbd.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
    ThrowIfFailed(device_->CreateBuffer(&cbd, nullptr, &constantBuffer_), "CreateBuffer constant");
}

void Renderer::Resize(int width, int height) {
    width_ = width;
    height_ = height;
    backbufferRTV_.Reset();
    ThrowIfFailed(swapChain_->ResizeBuffers(0, static_cast<UINT>(width), static_cast<UINT>(height), DXGI_FORMAT_UNKNOWN, 0), "ResizeBuffers");
    CreateBackbufferResources();
}

void Renderer::CreateBackbufferResources() {
    ComPtr<ID3D11Texture2D> backbuffer;
    ThrowIfFailed(swapChain_->GetBuffer(0, IID_PPV_ARGS(&backbuffer)), "GetBuffer backbuffer");
    ThrowIfFailed(device_->CreateRenderTargetView(backbuffer.Get(), nullptr, &backbufferRTV_), "CreateRenderTargetView");
}

void Renderer::CreateShaders() {
    const std::filesystem::path shaderPath = std::filesystem::current_path() / "shaders" / "MotionSync.hlsl";

    ComPtr<ID3DBlob> vsBlob;
    ComPtr<ID3DBlob> psBlob;
    ComPtr<ID3DBlob> errors;

    ThrowIfFailed(D3DCompileFromFile(shaderPath.c_str(), nullptr, D3D_COMPILE_STANDARD_FILE_INCLUDE, "VSMain", "vs_5_0", 0, 0, &vsBlob, &errors), "Compile VS");
    ThrowIfFailed(D3DCompileFromFile(shaderPath.c_str(), nullptr, D3D_COMPILE_STANDARD_FILE_INCLUDE, "PSMain", "ps_5_0", 0, 0, &psBlob, &errors), "Compile PS");

    ThrowIfFailed(device_->CreateVertexShader(vsBlob->GetBufferPointer(), vsBlob->GetBufferSize(), nullptr, &vs_), "CreateVertexShader");
    ThrowIfFailed(device_->CreatePixelShader(psBlob->GetBufferPointer(), psBlob->GetBufferSize(), nullptr, &ps_), "CreatePixelShader");

    const D3D11_INPUT_ELEMENT_DESC layout[] = {
        {"POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 0, D3D11_INPUT_PER_VERTEX_DATA, 0},
        {"TEXCOORD", 0, DXGI_FORMAT_R32G32_FLOAT,    0, 12, D3D11_INPUT_PER_VERTEX_DATA, 0},
    };
    ThrowIfFailed(device_->CreateInputLayout(layout, 2, vsBlob->GetBufferPointer(), vsBlob->GetBufferSize(), &inputLayout_), "CreateInputLayout");
}

void Renderer::CreateScreenQuad() {
    const std::array<Vertex, 6> vertices = {{
        {-1.0f, -1.0f, 0.0f, 0.0f, 1.0f},
        {-1.0f,  1.0f, 0.0f, 0.0f, 0.0f},
        { 1.0f,  1.0f, 0.0f, 1.0f, 0.0f},
        {-1.0f, -1.0f, 0.0f, 0.0f, 1.0f},
        { 1.0f,  1.0f, 0.0f, 1.0f, 0.0f},
        { 1.0f, -1.0f, 0.0f, 1.0f, 1.0f},
    }};

    D3D11_BUFFER_DESC bd{};
    bd.ByteWidth = static_cast<UINT>(sizeof(vertices));
    bd.Usage = D3D11_USAGE_DEFAULT;
    bd.BindFlags = D3D11_BIND_VERTEX_BUFFER;

    D3D11_SUBRESOURCE_DATA initData{};
    initData.pSysMem = vertices.data();

    ThrowIfFailed(device_->CreateBuffer(&bd, &initData, &vertexBuffer_), "CreateBuffer vertex");
}

void Renderer::Render(ID3D11Texture2D* source, float scanPos, const Config& cfg) {
    if (!source) {
        return;
    }

    ComPtr<ID3D11ShaderResourceView> srv;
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

    swapChain_->Present(cfg.vsync ? 1 : 0, 0);
}
