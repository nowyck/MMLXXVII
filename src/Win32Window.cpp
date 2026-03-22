#include "Win32Window.h"

#include <backends/imgui_impl_win32.h>
#include <stdexcept>

namespace {
constexpr wchar_t kClassName[] = L"MotionSyncStandaloneWindow";
}

void Win32Window::Create(const std::wstring& title, int width, int height, bool clickThrough) {
    HINSTANCE instance = GetModuleHandleW(nullptr);

    WNDCLASSW wc{};
    wc.lpfnWndProc = WndProc;
    wc.hInstance = instance;
    wc.lpszClassName = kClassName;
    wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
    RegisterClassW(&wc);

    DWORD exStyle = WS_EX_TOPMOST | WS_EX_LAYERED;
    if (clickThrough) {
        exStyle |= WS_EX_TRANSPARENT;
    }

    hwnd_ = CreateWindowExW(
        exStyle,
        kClassName,
        title.c_str(),
        WS_POPUP,
        0,
        0,
        width,
        height,
        nullptr,
        nullptr,
        instance,
        nullptr);

    if (!hwnd_) {
        throw std::runtime_error("CreateWindowExW failed");
    }

    SetLayeredWindowAttributes(hwnd_, 0, 255, LWA_ALPHA);
    ShowWindow(hwnd_, SW_SHOW);
    UpdateWindow(hwnd_);
}

bool Win32Window::PumpMessages() {
    MSG msg{};
    while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
        if (msg.message == WM_QUIT) {
            return false;
        }
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }
    return true;
}

LRESULT CALLBACK Win32Window::WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    if (ImGui_ImplWin32_WndProcHandler(hwnd, msg, wParam, lParam)) {
        return 1;
    }
    switch (msg) {
    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;
    default:
        return DefWindowProcW(hwnd, msg, wParam, lParam);
    }
}
