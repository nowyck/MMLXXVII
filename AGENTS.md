# MotionSyncStandalone agent guide

## Project goal
Build a standalone Windows app that captures a borderless game window or desktop output, applies a rolling-BFI style motion-clarity shader with Direct3D 11, and presents the result in a topmost borderless window.

## Current state
- Desktop Duplication capture path exists.
- D3D11 renderer exists.
- Rolling black-band shader exists.
- INI-based config exists.
- App window / loop exists.

## Immediate priorities
1. Add Windows.Graphics.Capture path for per-window capture with lower latency.
2. Keep Desktop Duplication as fallback for whole-display capture.
3. Add Dear ImGui overlay for mode switching and live tuning.
4. Add a clarity estimate panel that reports estimated clarity, FPS, and present/capture timings.
5. Improve error handling and logging.
6. Preserve a simple CMake + Visual Studio workflow.

## Coding rules
- Target Windows 10/11.
- Prefer GPU-to-GPU copy paths. Avoid CPU readback in the render loop.
- Keep changes minimal and compile-safe.
- Use RAII and ComPtr for COM objects.
- Keep exceptions only at app boundary; inside subsystems prefer explicit error returns where practical.
- Do not remove Desktop Duplication support while adding Windows.Graphics.Capture.

## Build / run assumptions
- Visual Studio 2022+
- CMake 3.21+
- Windows SDK with D3D11 and DXGI
- The app runs best with games in borderless fullscreen.

## Useful next tasks
- Implement CaptureBackend interface with DesktopDuplicationBackend and WgcBackend.
- Add monitor/window picker.
- Add ImGui overlay toggled with Insert.
- Add preset hotkeys F1/F2/F3.
