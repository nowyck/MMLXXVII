#pragma once

#include <d3d11.h>
#include <dxgi1_2.h>
#include <wrl/client.h>
#include <string>
#include "Config.h"

class CaptureManager {
public:
    void Initialize(ID3D11Device* device, const Config& cfg);
    bool AcquireNextFrame(ID3D11Texture2D** texture);
    std::string ActiveBackendName() const;

private:
    class Backend;
    class DesktopDuplicationBackend;
    class WgcBackend;

    std::unique_ptr<Backend> backend_;
    std::string backendName_ = "desktop_duplication";
};
