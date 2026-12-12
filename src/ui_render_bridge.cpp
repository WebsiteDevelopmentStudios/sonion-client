#include "sonion/ui_render_bridge.hpp"
#include "sonion/log.hpp"

#include <cstddef>

namespace {
constexpr std::uint32_t kUiRenderAbiVersion = 1;
constexpr float kPanelLeft = 12.0f;
constexpr float kPanelTop = 12.0f;
constexpr float kPanelRight = 148.0f;
constexpr float kPanelBottom = 38.0f;
}

bool SonionRenderHud(const SonionUiRenderApiV1* api) noexcept {
    if (api == nullptr) {
        sonion::logging::error("SonionRenderHud rejected a null renderer API.");
        return false;
    }

    constexpr std::size_t required_size = offsetof(SonionUiRenderApiV1, draw_text)
        + sizeof(SonionUiRenderApiV1::draw_text);
    if (api->struct_size < required_size || api->abi_version != kUiRenderAbiVersion
        || api->fill_rectangle == nullptr || api->draw_text == nullptr) {
        sonion::logging::error("SonionRenderHud rejected an incompatible renderer API.");
        return false;
    }

    try {
        api->fill_rectangle(
            api->user_data,
            kPanelLeft, kPanelTop, kPanelRight, kPanelBottom,
            0.035f, 0.045f, 0.065f, 0.88f);
        api->draw_text(
            api->user_data, "SonionClient",
            21.0f, 19.0f, 1.0f,
            0.94f, 0.96f, 1.0f, 1.0f);
        return true;
    } catch (...) {
        sonion::logging::error("SonionRenderHud renderer callback raised an exception.");
        return false;
    }
}
