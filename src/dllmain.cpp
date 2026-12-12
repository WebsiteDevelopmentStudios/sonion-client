#include "sonion/client.hpp"
#include <Windows.h>

#if defined(SONION_BUILD_DLL)
#define SONION_API extern "C" __declspec(dllexport)
#else
#define SONION_API extern "C"
#endif

SONION_API unsigned int SonionGetVersion() noexcept {
    return 0x00010000;
}

SONION_API bool SonionInitialize() noexcept {
    try {
        sonion::Client::instance().initialize();
        return true;
    } catch (...) {
        return false;
    }
}

BOOL APIENTRY DllMain(HMODULE, DWORD reason, LPVOID) {
    // Keep DllMain intentionally minimal; initialization is explicit.
    if (reason == DLL_PROCESS_ATTACH) DisableThreadLibraryCalls(GetModuleHandleW(nullptr));
    return TRUE;
}
