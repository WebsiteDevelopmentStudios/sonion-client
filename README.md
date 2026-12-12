# Sonion Client

Sonion is a Windows x64 Minecraft Bedrock client project. It is being rebuilt around Sonion-owned modules and a version-specific in-game integration layer; Horion is an architectural reference only.

## Sonion modules

- **Combat:** AimAssist, AutoClicker, Reach, TriggerBot, Hitbox, TargetHUD, Velocity
- **Visual:** ESP, PlayerESP, EntityESP, ChestESP, Tracers, NameTags, FullBright, Xray, Waypoints, Zoom, BlockOutline
- **Movement:** Fly, BoatFly, Speed, BHop, Step, Spider, NoFall, Jesus, AirJump, ElytraFly, Sprint, InventoryMove
- **Player:** AutoEat, AutoRespawn, AutoTotem, FastUse, NoSwing, AntiEffect, AutoArmor, Blink
- **World:** Nuker, Scaffold, Tower, FastBreak, AutoMine, ChestStealer, AutoFish
- **Misc:** AutoGG, ChatTweaks, Timer, Coords, Ping, CPS, FPS
- **GUI:** ClickGUI, HUD, ArrayList, Keystrokes, Radar, ArmorHUD, Watermark, Config

## Boat Fly

Sonion's BoatFly movement controller calculates a smoothed local velocity target from forward, strafe, and vertical input. A Minecraft-version-specific game adapter is still required to connect it to the live Bedrock boat entity.

A client-side controller cannot guarantee immunity from server position corrections. A server can still reject movement that violates its movement or anti-cheat rules.

## Build

GitHub Actions builds the Windows x64 project. Download the SonionClient-windows-x64 artifact from the Actions run.

## Current integration status

The module registry and BoatFly movement logic are Sonion-owned. The current menu remains a desktop UI scaffold; modules are not yet connected to live Minecraft state. In-game rendering, game hooks, and movement adapters require verified interfaces for the exact Minecraft Bedrock version being targeted.

Sonion does not collect Discord/account tokens and does not include undisclosed analytics or telemetry.
