# Sonion Client

Windows x64 desktop overlay project for Minecraft Bedrock.

## Build and run
GitHub Actions builds three files together. Download the `SonionClient-windows-x64` artifact and extract all files into one folder:
- `SonionLauncher.exe` starts/checks Minecraft and then starts the overlay.
- `SonionOverlay.exe` is the standalone overlay.
- `SonionClient.dll` is retained as a separate library build; the launcher does not inject it.

Press **Right Shift** to show or hide the overlay. The animated `SonionClient` title appears at the top-left when the overlay is open. Close the overlay process from Task Manager or exit it from its process menu.

## Diagnostics
The launcher reports errors in its console and appends details to `SonionLauncher.log` beside the executable. The overlay displays a Windows error dialog if initialization fails.

## Current limitations
This is a standalone desktop overlay, not an in-game Direct3D-rendered menu. It does not inject into Minecraft. Module switches are currently UI-only and do not change gameplay.
