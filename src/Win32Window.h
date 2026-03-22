#pragma once

#include <Windows.h>
#include <string>

class Win32Window {
public:
    void Create(const std::wstring& title, int width, int height, bool clickThrough);
    HWND Handle() const { return hwnd_; }
    bool PumpMessages();

private:
    static LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam);
    HWND hwnd_ = nullptr;
};
