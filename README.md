# Sonion Client

Windows x64 project for Minecraft Bedrock.

## Build
GitHub Actions builds `SonionClient.dll` and `SonionLauncher.exe` together. Download the `SonionClient-windows-x64` artifact and extract both files into the same folder.

## Launcher diagnostics
- `SonionLauncher.exe` requests Minecraft for Windows to start through its `minecraft:` app protocol.
- It checks whether `Minecraft.Windows.exe` appears and reports startup failures in the console and a Windows error dialog.
- Detailed diagnostics are appended to `SonionLauncher.log` beside the launcher.

The launcher does not inject the DLL into Minecraft. It only launches/checks Minecraft and reports diagnostics. The DLL currently provides a standalone Windows overlay; module switches are UI-only and are not connected to Minecraft gameplay or an in-game Direct3D renderer.

## Current UI
- Full-screen translucent dimming overlay, initially hidden after DLL load.
- Right Shift toggles the menu globally.
- Animated rainbow SonionClient title.
- Rounded category panels with animated refresh, clickable module toggles, draggable headers, and per-panel close/reopen chips.
- DWM backdrop blur is requested from Windows.
