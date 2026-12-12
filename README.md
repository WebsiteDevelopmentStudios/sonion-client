# Sonion Client

Sonion is a Windows x64 Minecraft Bedrock **in-process DLL** targeting **1.26.70**.

## Build output

The build produces only `SonionClient.dll`. There is no standalone overlay executable and no launcher executable. The intended menu and HUD must render from inside Minecraft through a version-checked in-process renderer integration.

## Modules

The registry currently contains the requested Combat, Visual, Movement, Player, World, Misc, and GUI module names. Registry entries are not yet proof of working gameplay behavior. Each feature needs a tested Bedrock 1.26.70 adapter before it can affect the game.

## Current implementation status

- DLL bootstrap initializes the module registry in the host process.
- Bedrock target version is pinned to 1.26.70.
- BoatFly has a standalone movement-controller calculation, but it is not connected to a live game entity.
- **The in-game menu, renderer integration, game hooks, and gameplay adapters are not implemented yet.** Right Shift cannot open an in-game menu until the in-process input and rendering layers exist.
- No external overlay or launcher is built or packaged.

## Safety

Sonion does not collect account or Discord tokens and does not include undisclosed analytics. Deliberately disruptive features such as server crashers, anti-cheat disablers, packet-cancelling bypasses, and chat-spam automation are excluded. PacketMonitor is intended for passive local diagnostics only.
