#pragma once
#include <string>
#include <vector>

namespace sonion {
struct Module {
    std::string name;
    std::string category;
    bool enabled{false};
    int keybind{0};
};

class Client {
public:
    static Client& instance();
    void initialize();
    const std::vector<Module>& modules() const noexcept;
    bool toggle_module(std::size_t index);
    bool set_enabled(const std::string& name, bool enabled);
private:
    std::vector<Module> modules_;
    bool initialized_{false};
};
}
