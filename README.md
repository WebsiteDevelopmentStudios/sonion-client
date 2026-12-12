# Sonion Client

Windows x64 native DLL project for Minecraft Bedrock.

## Build

GitHub Actions builds `SonionClient.dll` on pushes to `main`, pull requests, and manual runs. Tag a commit with `v0.1.0` (for example) to publish the DLL as a GitHub Release asset.

## Current status

This is the initial native client foundation:
- C++20 Windows DLL
- Exported version and initialization functions
- Module registry organized into Combat, Visual, Movement, Player, World, Misc, and GUI
- GitHub Actions x64 build and release workflow

**Important:** The current build is a scaffold, not a functioning in-game cheat client. The module list is a registry only; game integration, rendering, ClickGUI, and module behavior have not yet been implemented. No injector is included.
