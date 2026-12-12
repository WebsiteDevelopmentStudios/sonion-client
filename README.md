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
- A versioned `SonionRenderHud` callback bridge draws only the `SonionClient` text at the top-left (8, 8); the first visual test intentionally has no panel or background.
- **The Bedrock render-context hook and Right Shift input hook are not implemented yet.** The callback bridge is not called automatically, so this change does not make the label appear in-game by itself.
- No external overlay or launcher is built or packaged.

## Safety

Sonion does not collect account or Discord tokens and does not include undisclosed analytics. Deliberately disruptive features such as server crashers, anti-cheat disablers, packet-cancelling bypasses, and chat-spam automation are excluded. PacketMonitor is intended for passive local diagnostics only.
