# Sonion Client

Sonion is a Windows x64 Minecraft Bedrock client project. The client is being rebuilt around Sonion-owned modules and a version-specific in-game integration layer; Horion is an architectural reference only.

## Module registry

- **Combat:** KillAura, AimAssist, AutoClicker, Reach, TriggerBot, Hitbox, Velocity, CrystalAura, Critical, Surround, AutoTrap, TargetHUD
- **Visual:** ESP, PlayerESP, EntityESP, ItemESP, Tracers, NameTags, FullBright, Xray, Waypoints, Zoom, BlockOutline, Freecam, StorageESP, BlockESP, NoHurtCam, NoFog
- **Movement:** Fly, Jetpack, BoatFly, Speed, BHop, Step, HighJump, Spider, NoFall, Jesus, Phase, Glide, ElytraFly, AirJump, AutoSprint, AntiVoid, Scaffold, Tower
- **Player:** AutoEat, AutoRespawn, AutoTotem, FastUse, NoSwing, AntiEffect, AutoArmor, InventoryCleaner, ChestStealer, Regen
- **World:** Nuker, FastBreak, SpeedMine, AutoMine, Breaker, AutoFish, ChestESP
- **Misc:** Timer, Coords, Ping, CPS, FPS, Derp, PacketMonitor, ChatTweaks, AutoGG
- **GUI:** ClickGUI, HUD, ArrayList, Keystrokes, Radar, ArmorHUD, Watermark, Config

The GUI registry currently exposes module toggles; a listed toggle is not a claim that its game behavior is implemented. Each feature needs a tested Bedrock-version adapter before it can affect gameplay.

## Boat Fly

Sonion's BoatFly movement controller calculates a smoothed local velocity target from forward, strafe, and vertical input. A Minecraft-version-specific game adapter is still required to connect it to the live Bedrock boat entity. A client-side controller cannot guarantee immunity from server position corrections; servers can reject movement that violates their rules.

## Safety boundaries

Sonion does not collect account or Discord tokens and does not include undisclosed analytics. Deliberately disruptive features are excluded: server crashers, anti-cheat disablers, packet-cancelling/spoofing bypasses, and chat-spam automation. PacketMonitor is intended only for local, passive diagnostics.

## Build and integration status

GitHub Actions builds the Windows x64 project. Download the SonionClient-windows-x64 artifact from the Actions run. The current menu remains a desktop UI scaffold; live in-game rendering, hooks, and movement adapters still need verified interfaces for the exact Bedrock version being targeted.
