# MotionSync roadmap

## Milestone 1: lower-latency capture ✅
- Add `CaptureBackend` abstraction.
- Keep `DesktopDuplicationBackend`.
- Add `WgcBackend` using `Windows.Graphics.Capture` for per-window capture.
- Add backend selection in config.
- Make window capture the preferred path.

## Milestone 2: overlay UI ✅
- Add Dear ImGui for Win32 + D3D11.
- Insert toggles the UI.
- Add presets: Soft, Balanced, Competitive.
- Add sliders for thickness, intensity, and speed.

## Milestone 3: clarity and timing panel ✅
- Show capture FPS, render FPS, present interval, and an estimated clarity score.
- Add a small status line for active backend and target source.

## Milestone 4: packaging (in progress)
- Add app icon.
- Add logs directory.
- Add installer project.
- Create release zip and install instructions.

## Milestone 5: beta release
- Ship a free beta to a small tester pool.
- Gather monitor, GPU, game, and latency feedback.
