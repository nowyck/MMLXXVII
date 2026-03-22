# Task: add Windows.Graphics.Capture while keeping Desktop Duplication fallback

You are working in a Windows C++ / D3D11 repository.

Goal:
- Add a `CaptureBackend` abstraction.
- Keep the existing Desktop Duplication path as `DesktopDuplicationBackend`.
- Add a new `WgcBackend` using `Windows.Graphics.Capture` for per-window capture.
- Make the new backend selectable from config.
- Prefer the WGC backend for borderless game-window capture.

Constraints:
- Keep the repo buildable in Visual Studio 2022 and CMake.
- Use `Microsoft::WRL::ComPtr` and RAII.
- Avoid CPU readback in the main loop.
- Keep changes incremental and conservative.
- Update README if build steps change.

Deliverables:
- New capture backend interface and implementations.
- Config setting for `backend=desktop_duplication|wgc`.
- Minimal source picker stub or TODO path if interactive picker is too large for one pass.
- Build notes for any WinRT headers/libraries needed.
