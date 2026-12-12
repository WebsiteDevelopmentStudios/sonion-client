# Sonion Client

Windows x64 native DLL project for Minecraft Bedrock.

## Build

GitHub Actions builds `SonionClient.dll` on pushes to `main`, pull requests, and manual runs. Tag a commit with `v0.1.0` to publish the DLL as a GitHub Release asset.

## Current implementation

- Native C++20 Windows DLL.
- Exported `SonionInitialize` and `SonionGetVersion` entry points.
- Clickable seven-column ClickGUI: Combat, Visual, Movement, Player, World, Misc, and Gui.
- Module registry based on the supplied reference screenshot.
- F4 hides/shows the menu; Escape closes it.
- GitHub Actions x64 build and release workflow.

The current modules are **UI toggles only**. They do not yet alter Minecraft gameplay, render ESP, or implement combat/movement behavior. The menu is a standalone Win32 window rather than an in-game Direct3D overlay. No injector is included.
