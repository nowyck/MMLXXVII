#include "App.h"

#include <Windows.h>
#include <exception>

int WINAPI wWinMain(HINSTANCE, HINSTANCE, PWSTR, int) {
    try {
        SetProcessDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
        App app;
        app.Run();
        return 0;
    } catch (const std::exception& ex) {
        MessageBoxA(nullptr, ex.what(), "MotionSyncStandalone", MB_ICONERROR | MB_OK);
        return 1;
    }
}
