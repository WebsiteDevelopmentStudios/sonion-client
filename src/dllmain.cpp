#include "sonion/client.hpp"
#include <Windows.h>

#if defined(SONION_BUILD_DLL)
#define SONION_API extern "C" __declspec(dllexport)
#else
#define SONION_API extern "C"
#endif

SONION_API unsigned int SonionGetVersion() noexcept { return 0x00010000; }

SONION_API bool SonionInitialize() noexcept {
    HANDLE thread = CreateThread(nullptr, 0,
        [](LPVOID) -> DWORD {
            try { sonion::Client::instance().run_overlay(); }
            catch (...) { return 1; }
            return 0;
        }, nullptr, 0, nullptr);
    if (!thread) return false;
    CloseHandle(thread);
    return true;
}

BOOL APIENTRY DllMain(HMODULE module, DWORD reason, LPVOID) {
    if (reason == DLL_PROCESS_ATTACH) DisableThreadLibraryCalls(module);
    return TRUE;
}
