# Sonion Client

Windows x64 native DLL project for Minecraft Bedrock.

## Build
GitHub Actions builds `SonionClient.dll` on pushes to `main`, pull requests, and manual runs.

## Current UI
- Full-screen translucent dimming overlay, initially hidden after DLL load.
- Right Shift toggles the menu globally.
- Animated rainbow SonionClient title.
- Rounded category panels with animated refresh, clickable module toggles, draggable headers, and per-panel close/reopen chips.
- DWM backdrop blur is requested from Windows.

Module switches currently change UI state only. They are not yet connected to Minecraft gameplay or an in-game Direct3D renderer. No injector is included.
