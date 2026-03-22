#pragma once

#include <d3d11.h>
#include <dxgi1_2.h>
#include <wrl/client.h>

class CaptureManager {
public:
    void Initialize(ID3D11Device* device, int outputIndex);
    bool AcquireNextFrame(ID3D11Texture2D** texture);
    DXGI_OUTPUT_DESC OutputDesc() const { return outputDesc_; }

private:
    Microsoft::WRL::ComPtr<IDXGIOutputDuplication> duplication_;
    DXGI_OUTPUT_DESC outputDesc_{};
};
