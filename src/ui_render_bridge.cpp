#include "sonion/ui_render_bridge.hpp"
#include "sonion/log.hpp"

#include <cstddef>

namespace {
constexpr std::uint32_t kUiRenderAbiVersion = 1;
constexpr float kTextLeft = 8.0f;
constexpr float kTextTop = 8.0f;
}

bool SonionRenderHud(const SonionUiRenderApiV1* api) noexcept {
    if (api == nullptr) {
        sonion::logging::error("SonionRenderHud rejected a null renderer API.");
        return false;
    }

    constexpr std::size_t required_size = offsetof(SonionUiRenderApiV1, draw_text)
        + sizeof(SonionUiRenderApiV1::draw_text);
    if (api->struct_size < required_size || api->abi_version != kUiRenderAbiVersion
        || api->draw_text == nullptr) {
        sonion::logging::error("SonionRenderHud rejected an incompatible renderer API.");
        return false;
    }

    try {
        // Keep the first in-game test deliberately small: text only, no panel.
        api->draw_text(
            api->user_data, "SonionClient",
            kTextLeft, kTextTop, 1.0f,
            0.94f, 0.96f, 1.0f, 1.0f);
        return true;
    } catch (...) {
        sonion::logging::error("SonionRenderHud renderer callback raised an exception.");
        return false;
    }
}
