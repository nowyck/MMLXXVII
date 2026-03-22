#include "CaptureManager.h"
#include "D3DHelpers.h"

#include <dxgi1_6.h>
#include <wrl/client.h>

using Microsoft::WRL::ComPtr;

void CaptureManager::Initialize(ID3D11Device* device, int outputIndex) {
    ComPtr<IDXGIDevice> dxgiDevice;
    ThrowIfFailed(device->QueryInterface(IID_PPV_ARGS(&dxgiDevice)), "QueryInterface IDXGIDevice");

    ComPtr<IDXGIAdapter> adapter;
    ThrowIfFailed(dxgiDevice->GetAdapter(&adapter), "GetAdapter");

    ComPtr<IDXGIOutput> output;
    ThrowIfFailed(adapter->EnumOutputs(outputIndex, &output), "EnumOutputs");
    ThrowIfFailed(output->GetDesc(&outputDesc_), "GetDesc");

    ComPtr<IDXGIOutput1> output1;
    ThrowIfFailed(output.As(&output1), "As IDXGIOutput1");

    ThrowIfFailed(output1->DuplicateOutput(device, &duplication_), "DuplicateOutput");
}

bool CaptureManager::AcquireNextFrame(ID3D11Texture2D** texture) {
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
