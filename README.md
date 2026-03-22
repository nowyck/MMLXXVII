# MotionSyncStandalone

Standalone Windows MVP for a game-agnostic rolling-BFI style post-process using Direct3D 11 with a Windows Graphics Capture path and an ImGui overlay.

## What this repo contains
- **Capture backends**: DXGI Desktop Duplication and Windows Graphics Capture (preferred).
- **Overlay**: Dear ImGui overlay (Insert to toggle) with presets and live sliders.
- **Metrics**: Capture/Render FPS, present interval, backend indicator, clarity estimate.
- **Renderer**: D3D11 full-screen pass with rolling black-band shader in `shaders/MotionSync.hlsl`.
- **Window**: Win32 topmost borderless presentation window.
- **Config**: INI-based tuning in `config/config.ini`.

## Current status
- Windows Graphics Capture backend added (per-monitor) with Desktop Duplication fallback.
- ImGui overlay with presets and live controls.
- Clarity/timing panel (estimate only).
- Ready to package a beta zip.

## Build
Requirements:
- Windows 10/11
- Visual Studio 2022 or newer with Desktop development with C++
- CMake 3.21+
- Windows SDK with D3D11 / DXGI

### Visual Studio
1. Open the repo folder in Visual Studio, or run CMake configure.
2. Build `MotionSyncStandalone` in `Release` (x64).
3. Run from the repo root so `config/config.ini` and `shaders/MotionSync.hlsl` are found.

### Command line
```powershell
cmake -S . -B build -A x64
cmake --build build --config Release
```

### Packaging (beta zip)
1. Build `Release`.
2. Copy `MotionSyncStandalone.exe`, `config/`, `shaders/`, and `LICENSE` (if present) into a folder `MotionSyncBeta`.
3. Add a `logs/` empty folder.
4. Zip `MotionSyncBeta` for testers.

### Installer (Inno Setup)
1. Build `Release` to `build/Release`.
2. Install [Inno Setup](https://jrsoftware.org/isdl.php) (or use `iscc` if already installed).
3. Run `iscc packaging/MotionSyncInstaller.iss`.
4. Output exe is written to `packaging/output/MotionSyncStandalone-Setup.exe`.

## Run
- Set your game to **borderless fullscreen**.
- Run `MotionSyncStandalone.exe`.
- Press `Insert` to toggle overlay (presets/sliders, metrics).
- Press `Esc` to exit.

## Config
Edit `config/config.ini`:
- `backend`: `wgc` (default) or `desktop_duplication`.
- `output`: target monitor index.
- `thickness`: width of the rolling dark band.
- `intensity`: darkness of the band.
- `speed`: scan speed.
- `vsync`: whether presentation uses vsync.
- `click_through`: whether the topmost window is click-through.

## Suggested starting values for a 360 Hz OLED
- `backend=wgc`
- `thickness=0.11` to `0.13`
- `intensity=0.88` to `0.92`
- `speed=1.00` to `1.03`
- Game: borderless fullscreen
- Monitor: 360 Hz
- FreeSync/Adaptive Sync: on
- Motion blur: off

## Repository guide for Codex
- Project instructions: `AGENTS.md`
- Codex project config: `.codex/config.toml`
- Suggested task prompts: `prompts/`
- Milestone plan: `docs/ROADMAP.md`
- Upload guide: `docs/UPLOAD_TO_CODEX.md`

## Important limitations
- Best in borderless fullscreen.
- Fullscreen exclusive is not the target mode.
- This does not control scanout timing like hardware strobing solutions.
- Clarity values should be framed as estimates, not scientific measurements.
