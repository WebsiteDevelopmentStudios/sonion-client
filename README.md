# Sonion Client

Sonion is a Windows x64 Minecraft Bedrock client project. The current target is **Minecraft Bedrock 1.26.70**. The client is being rebuilt around Sonion-owned modules and a version-specific in-game integration layer; Horion is an architectural reference only.

## Target version

- Minecraft Bedrock: `1.26.70`
- Platform: Windows x64
- Build target is pinned through `SONION_BEDROCK_VERSION` in CMake.
- Do not reuse offsets, signatures, or layouts from another Bedrock release without validating them against this exact executable.

## Module registry

- **Combat:** KillAura, AimAssist, AutoClicker, Reach, TriggerBot, Hitbox, Velocity, CrystalAura, Critical, Surround, AutoTrap, TargetHUD
- **Visual:** ESP, PlayerESP, EntityESP, ItemESP, Tracers, NameTags, FullBright, Xray, Waypoints, Zoom, BlockOutline, Freecam, StorageESP, BlockESP, NoHurtCam, NoFog
- **Movement:** Fly, Jetpack, BoatFly, Speed, BHop, Step, HighJump, Spider, NoFall, Jesus, Phase, Glide, ElytraFly, AirJump, AutoSprint, AntiVoid, Scaffold, Tower
- **Player:** AutoEat, AutoRespawn, AutoTotem, FastUse, NoSwing, AntiEffect, AutoArmor, InventoryCleaner, ChestStealer, Regen
- **World:** Nuker, FastBreak, SpeedMine, AutoMine, Breaker, AutoFish, ChestESP
- **Misc:** Timer, Coords, Ping, CPS, FPS, Derp, PacketMonitor, ChatTweaks, AutoGG
- **GUI:** ClickGUI, HUD, ArrayList, Keystrokes, Radar, ArmorHUD, Watermark, Config

The GUI registry currently exposes module toggles; a listed toggle is not a claim that its game behavior is implemented. Each feature needs a tested Bedrock 1.26.70 adapter before it can affect gameplay.

## Boat Fly

Sonion's BoatFly movement controller calculates a smoothed local velocity target from forward, strafe, and vertical input. A Minecraft-version-specific game adapter is still required to connect it to the live Bedrock boat entity. A client-side controller cannot guarantee immunity from server position corrections; servers can reject movement that violates their rules.

## Safety boundaries

Sonion does not collect account or Discord tokens and does not include undisclosed analytics. Deliberately disruptive features are excluded: server crashers, anti-cheat disablers, packet-cancelling/spoofing bypasses, and chat-spam automation. PacketMonitor is intended only for local, passive diagnostics.

## Build and integration status

GitHub Actions builds the Windows x64 project. Download the SonionClient-windows-x64 artifact from the Actions run. **The current menu remains a desktop UI scaffold, not a functioning in-game client.** Live in-game rendering, verified 1.26.70 interfaces, and gameplay adapters are not implemented yet. A successful compile of the scaffold must not be mistaken for a working in-game DLL.
