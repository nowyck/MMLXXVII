# Task: add Dear ImGui overlay

Goal:
- Add Dear ImGui to the standalone app.
- Toggle overlay with Insert.
- Add ON/OFF checkbox, preset buttons, sliders for thickness/intensity/speed, and a small status panel.
- Keep the app stable when the overlay is hidden.

Constraints:
- Use official Win32 + D3D11 backend files for ImGui.
- Keep UI code isolated from render core where possible.
- Preserve Esc to exit.
