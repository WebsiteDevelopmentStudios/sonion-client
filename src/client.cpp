#include "sonion/client.hpp"
#include <algorithm>

namespace sonion {

Client& Client::instance() {
    static Client client;
    return client;
}

void Client::initialize() {
    if (initialized_) return;
    modules_ = {
        {"KillAura","Combat"}, {"AimAssist","Combat"}, {"AutoClicker","Combat"},
        {"Reach","Combat"}, {"TriggerBot","Combat"}, {"Hitbox","Combat"},
        {"Velocity","Combat"}, {"CrystalAura","Combat"}, {"Critical","Combat"},
        {"Surround","Combat"}, {"AutoTrap","Combat"}, {"TargetHUD","Combat"},
        {"ESP","Visual"}, {"PlayerESP","Visual"}, {"EntityESP","Visual"},
        {"ItemESP","Visual"}, {"Tracers","Visual"}, {"NameTags","Visual"},
        {"FullBright","Visual"}, {"Xray","Visual"}, {"Waypoints","Visual"},
        {"Zoom","Visual"}, {"BlockOutline","Visual"}, {"Freecam","Visual"},
        {"StorageESP","Visual"}, {"BlockESP","Visual"}, {"NoHurtCam","Visual"},
        {"NoFog","Visual"},
        {"Fly","Movement"}, {"Jetpack","Movement"}, {"BoatFly","Movement"},
        {"Speed","Movement"}, {"BHop","Movement"}, {"Step","Movement"},
        {"HighJump","Movement"}, {"Spider","Movement"}, {"NoFall","Movement"},
        {"Jesus","Movement"}, {"Phase","Movement"}, {"Glide","Movement"},
        {"ElytraFly","Movement"}, {"AirJump","Movement"}, {"AutoSprint","Movement"},
        {"AntiVoid","Movement"}, {"Scaffold","Movement"}, {"Tower","Movement"},
        {"AutoEat","Player"}, {"AutoRespawn","Player"}, {"AutoTotem","Player"},
        {"FastUse","Player"}, {"NoSwing","Player"}, {"AntiEffect","Player"},
        {"AutoArmor","Player"}, {"InventoryCleaner","Player"}, {"ChestStealer","Player"},
        {"Regen","Player"},
        {"Nuker","World"}, {"FastBreak","World"}, {"SpeedMine","World"},
        {"AutoMine","World"}, {"Breaker","World"}, {"AutoFish","World"},
        {"ChestESP","World"},
        {"Timer","Misc"}, {"Coords","Misc"}, {"Ping","Misc"}, {"CPS","Misc"},
        {"FPS","Misc"}, {"Derp","Misc"}, {"PacketMonitor","Misc"},
        {"ChatTweaks","Misc"}, {"AutoGG","Misc"},
        {"ClickGUI","Gui"}, {"HUD","Gui"}, {"ArrayList","Gui"},
        {"Keystrokes","Gui"}, {"Radar","Gui"}, {"ArmorHUD","Gui"},
        {"Watermark","Gui"}, {"Config","Gui"}
    };
    initialized_ = true;
}

const std::vector<Module>& Client::modules() const noexcept {
    return modules_;
}

bool Client::toggle_module(std::size_t index) {
    if (index >= modules_.size()) return false;
    modules_[index].enabled = !modules_[index].enabled;
    return true;
}

bool Client::set_enabled(const std::string& name, bool enabled) {
    const auto it = std::find_if(modules_.begin(), modules_.end(),
        [&](const Module& module) { return module.name == name; });
    if (it == modules_.end()) return false;
    it->enabled = enabled;
    return true;
}

} // namespace sonion
