# MotionSyncStandalone

Standalone Windows MVP for a game-agnostic rolling-BFI style post-process using Direct3D 11.

## What this repo contains
- DXGI Desktop Duplication capture path for whole-display capture.
- D3D11 renderer and full-screen pass.
- Rolling black-band shader in `shaders/MotionSync.hlsl`.
- Win32 topmost borderless presentation window.
- INI-based tuning in `config/config.ini`.

## Current status
This repo is a **Codex-ready foundation**. It builds the desktop-output path now, and it is organized so Codex can finish the next milestones cleanly:
1. add `Windows.Graphics.Capture` for per-window capture,
2. add Dear ImGui overlay,
3. add clarity estimate + timing panel,
4. package the app for beta release.

## Build
Requirements:
- Windows 10/11
- Visual Studio 2022 or newer with Desktop development with C++
- CMake 3.21+
- Windows SDK with D3D11 / DXGI

### Visual Studio
1. Open the repo folder in Visual Studio, or run CMake configure.
2. Build `MotionSyncStandalone` in `Release`.
3. Run from the repo root so `config/config.ini` and `shaders/MotionSync.hlsl` are found.

### Command line
```powershell
cmake -S . -B build -A x64
cmake --build build --config Release
```

## Run
- Set your game to **borderless fullscreen**.
- Run `MotionSyncStandalone.exe`.
- Press `Esc` to exit.

## Config
Edit `config/config.ini`:
- `thickness`: width of the rolling dark band.
- `intensity`: darkness of the band.
- `speed`: scan speed.
- `output`: target monitor index for Desktop Duplication.
- `vsync`: whether presentation uses vsync.
- `click_through`: whether the topmost window is click-through.

## Suggested starting values for a 360 Hz OLED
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
