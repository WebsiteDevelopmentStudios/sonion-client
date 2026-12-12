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
        {"Aimbot", "Combat"}, {"AntiCrystal", "Combat"}, {"AutoClicker", "Combat"},
        {"BlockOutline", "Visual"}, {"ESP", "Visual"}, {"Tracers", "Visual"},
        {"AirJump", "Movement"}, {"Fly", "Movement"}, {"Speed", "Movement"},
        {"AutoArmor", "Player"}, {"AutoTotem", "Player"}, {"Blink", "Player"},
        {"AutoFish", "World"}, {"ChestAura", "World"}, {"Xray", "World"},
        {"Chat", "Misc"}, {"Freecam", "Misc"}, {"Timer", "Misc"},
        {"ClickGUI", "Gui"}, {"HUD", "Gui"}, {"Keybinds", "Gui"}
    };
    initialized_ = true;
}

const std::vector<Module>& Client::modules() const noexcept { return modules_; }

bool Client::set_enabled(const std::string& name, bool enabled) {
    const auto it = std::find_if(modules_.begin(), modules_.end(),
        [&](const Module& module) { return module.name == name; });
    if (it == modules_.end()) return false;
    it->enabled = enabled;
    return true;
}
}
