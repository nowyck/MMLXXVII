#include "CaptureManager.h"
#include "D3DHelpers.h"

#include <dxgi1_6.h>
#include <wrl/client.h>
#include <windows.graphics.capture.h>
#include <windows.graphics.capture.interop.h>
#include <windows.graphics.directx.direct3d11.interop.h>
#include <winrt/base.h>
#include <winrt/Windows.Graphics.Capture.h>
#include <winrt/Windows.Graphics.DirectX.Direct3D11.h>
#include <memory>
#include <string>

using Microsoft::WRL::ComPtr;
using winrt::com_ptr;

class CaptureManager::Backend {
public:
    virtual ~Backend() = default;
    virtual bool Initialize(ID3D11Device* device, int outputIndex) = 0;
    virtual bool AcquireNextFrame(ID3D11Texture2D** texture) = 0;
    virtual const char* Name() const = 0;
};

class CaptureManager::DesktopDuplicationBackend : public CaptureManager::Backend {
public:
    bool Initialize(ID3D11Device* device, int outputIndex) override {
        ComPtr<IDXGIDevice> dxgiDevice;
        ThrowIfFailed(device->QueryInterface(IID_PPV_ARGS(&dxgiDevice)), "QueryInterface IDXGIDevice");

        ComPtr<IDXGIAdapter> adapter;
        ThrowIfFailed(dxgiDevice->GetAdapter(&adapter), "GetAdapter");

        ComPtr<IDXGIOutput> output;
        ThrowIfFailed(adapter->EnumOutputs(outputIndex, &output), "EnumOutputs");

        ComPtr<IDXGIOutput1> output1;
        ThrowIfFailed(output.As(&output1), "As IDXGIOutput1");

        ThrowIfFailed(output1->DuplicateOutput(device, &duplication_), "DuplicateOutput");
        return true;
    }

    bool AcquireNextFrame(ID3D11Texture2D** texture) override {
        if (!texture) {
            return false;
        }
        *texture = nullptr;

        DXGI_OUTDUPL_FRAME_INFO frameInfo{};
        ComPtr<IDXGIResource> resource;
        const HRESULT hr = duplication_->AcquireNextFrame(0, &frameInfo, &resource);

        if (hr == DXGI_ERROR_WAIT_TIMEOUT) {
            return false;
        }

        if (hr == DXGI_ERROR_ACCESS_LOST) {
            return false;
        }

        ThrowIfFailed(hr, "AcquireNextFrame");

        ComPtr<ID3D11Texture2D> frameTexture;
        ThrowIfFailed(resource.As(&frameTexture), "As ID3D11Texture2D");
        *texture = frameTexture.Detach();

        duplication_->ReleaseFrame();
        return true;
    }

    const char* Name() const override { return "desktop_duplication"; }

private:
    ComPtr<IDXGIOutputDuplication> duplication_;
};

// Helper to convert ID3D11Device to WinRT IDirect3DDevice.
static winrt::Windows::Graphics::DirectX::Direct3D11::IDirect3DDevice CreateDirect3DDevice(ID3D11Device* device) {
    com_ptr<IDXGIDevice> dxgiDevice;
    ThrowIfFailed(device->QueryInterface(IID_PPV_ARGS(dxgiDevice.put())), "QueryInterface IDXGIDevice");

    winrt::Windows::Graphics::DirectX::Direct3D11::IDirect3DDevice d3dDevice{ nullptr };
    com_ptr<IInspectable> inspectable;
    ThrowIfFailed(CreateDirect3D11DeviceFromDXGIDevice(dxgiDevice.get(), reinterpret_cast<IInspectable**>(winrt::put_abi(d3dDevice))), "CreateDirect3D11DeviceFromDXGIDevice");
    return d3dDevice;
}

class CaptureManager::WgcBackend : public CaptureManager::Backend {
public:
    bool Initialize(ID3D11Device* device, int outputIndex) override {
        device_ = device;
        device_->GetImmediateContext(&context_);

        auto d3dDevice = CreateDirect3DDevice(device);

        com_ptr<IDXGIDevice> dxgiDevice;
        ThrowIfFailed(device->QueryInterface(IID_PPV_ARGS(dxgiDevice.put())), "QueryInterface IDXGIDevice");
        com_ptr<IDXGIAdapter> adapter;
        ThrowIfFailed(dxgiDevice->GetAdapter(adapter.put()), "GetAdapter");
        com_ptr<IDXGIOutput> output;
        HRESULT hrEnum = adapter->EnumOutputs(outputIndex, output.put());
        if (FAILED(hrEnum)) {
            return false;
        }

        DXGI_OUTPUT_DESC desc{};
        output->GetDesc(&desc);

        com_ptr<IGraphicsCaptureItemInterop> interop = winrt::get_activation_factory<winrt::Windows::Graphics::Capture::GraphicsCaptureItem, IGraphicsCaptureItemInterop>();
        winrt::Windows::Graphics::Capture::GraphicsCaptureItem item{ nullptr };
        const HRESULT hr = interop->CreateForMonitor(desc.Monitor, winrt::guid_of<winrt::Windows::Graphics::Capture::GraphicsCaptureItem>(), winrt::put_abi(item));
        if (FAILED(hr) || !item) {
            return false;
        }
        item_ = item;

        framePool_ = winrt::Windows::Graphics::Capture::Direct3D11CaptureFramePool::Create(d3dDevice, winrt::Windows::Graphics::DirectX::DirectXPixelFormat::B8G8R8A8UIntNormalized, 2, item_.Size());
        session_ = framePool_.CreateCaptureSession(item_);
        session_.IsCursorCaptureEnabled(false);
        session_.StartCapture();
        return true;
    }

    bool AcquireNextFrame(ID3D11Texture2D** texture) override {
        if (!texture) {
            return false;
        }
        *texture = nullptr;

        if (!framePool_) {
            return false;
        }

        auto frame = framePool_.TryGetNextFrame();
        if (!frame) {
            return false;
        }

        auto surface = frame.Surface();
        com_ptr<IDirect3DDxgiInterfaceAccess> access = surface.as<IDirect3DDxgiInterfaceAccess>();
        com_ptr<ID3D11Texture2D> src;
        access->GetInterface(__uuidof(ID3D11Texture2D), src.put_void());

        if (!src) {
            frame.Close();
            return false;
        }

        D3D11_TEXTURE2D_DESC desc{};
        src->GetDesc(&desc);
        desc.BindFlags = D3D11_BIND_SHADER_RESOURCE;
        desc.MiscFlags = 0;

        ComPtr<ID3D11Texture2D> copy;
        ThrowIfFailed(device_->CreateTexture2D(&desc, nullptr, &copy), "CreateTexture2D copy");
        context_->CopyResource(copy.Get(), src.get());

        frame.Close();

        *texture = copy.Detach();
        return true;
    }

    const char* Name() const override { return "wgc"; }

private:
    winrt::Windows::Graphics::Capture::Direct3D11CaptureFramePool framePool_{ nullptr };
    winrt::Windows::Graphics::Capture::GraphicsCaptureSession session_{ nullptr };
    winrt::Windows::Graphics::Capture::GraphicsCaptureItem item_{ nullptr };

    ComPtr<ID3D11Device> device_;
    ComPtr<ID3D11DeviceContext> context_;
};

void CaptureManager::Initialize(ID3D11Device* device, const Config& cfg) {
    winrt::init_apartment(winrt::apartment_type::single_threaded);

    std::unique_ptr<Backend> chosen;
    if (cfg.backend == Config::Backend::Wgc) {
        chosen = std::make_unique<WgcBackend>();
        if (!chosen->Initialize(device, cfg.targetOutput)) {
            chosen.reset();
        }
    }

    if (!chosen) {
        chosen = std::make_unique<DesktopDuplicationBackend>();
        chosen->Initialize(device, cfg.targetOutput);
    }

    backendName_ = chosen->Name();
    backend_ = std::move(chosen);
}

bool CaptureManager::AcquireNextFrame(ID3D11Texture2D** texture) {
    if (!backend_) {
        return false;
    }
    return backend_->AcquireNextFrame(texture);
}

std::string CaptureManager::ActiveBackendName() const {
    return backendName_;
}
