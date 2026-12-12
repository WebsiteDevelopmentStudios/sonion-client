#pragma once

#include <cstdint>

// Versioned callback bridge for Bedrock's native UI renderer.
// A verified Bedrock render callback must populate this table for each frame.
struct SonionUiRenderApiV1 {
    std::uint32_t struct_size;
    std::uint32_t abi_version;
    void* user_data;
    void (*fill_rectangle)(
        void* user_data,
        float left, float top, float right, float bottom,
        float red, float green, float blue, float alpha);
    void (*draw_text)(
        void* user_data,
        const char* utf8_text,
        float x, float y, float scale,
        float red, float green, float blue, float alpha);
};

#if defined(SONION_BUILD_DLL)
#define SONION_UI_API extern "C" __declspec(dllexport)
#else
#define SONION_UI_API extern "C"
#endif

// Called by Sonion's future version-verified Bedrock UI render adapter.
// The supplied callbacks must target Minecraft's in-process UI renderer.
SONION_UI_API bool SonionRenderHud(const SonionUiRenderApiV1* api) noexcept;
