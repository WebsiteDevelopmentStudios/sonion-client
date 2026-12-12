#include "sonion/client.hpp"
#include <Windows.h>
#include <atomic>

#if defined(SONION_BUILD_DLL)
#define SONION_API extern "C" __declspec(dllexport)
#else
#define SONION_API extern "C"
#endif

namespace {
std::atomic_bool g_started{false};

DWORD WINAPI sonion_initialize(void*) noexcept {
    try {
        // Runs inside the Minecraft process after the loader lock is released.
        // Rendering and game adapters are initialized in later, version-checked stages.
        sonion::Client::instance().initialize();
    } catch (...) {
        g_started.store(false);
        return 1;
    }
    g_started.store(false);
    return 0;
}

bool start_sonion() noexcept {
    bool expected = false;
    if (!g_started.compare_exchange_strong(expected, true)) return true;
    HANDLE thread = CreateThread(nullptr, 0, sonion_initialize, nullptr, 0, nullptr);
    if (!thread) {
        g_started.store(false);
        return false;
    }
    CloseHandle(thread);
    return true;
}
}

SONION_API unsigned int SonionGetVersion() noexcept { return 0x00010000; }
SONION_API bool SonionInitialize() noexcept { return start_sonion(); }

BOOL APIENTRY DllMain(HMODULE module, DWORD reason, LPVOID) {
    if (reason == DLL_PROCESS_ATTACH) {
        DisableThreadLibraryCalls(module);
        start_sonion();
    }
    return TRUE;
}
