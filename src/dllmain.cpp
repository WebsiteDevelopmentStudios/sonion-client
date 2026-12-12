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

DWORD WINAPI sonion_worker(void*) noexcept {
    try {
        sonion::Client::instance().run_overlay();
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
    HANDLE thread = CreateThread(nullptr, 0, sonion_worker, nullptr, 0, nullptr);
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
        // Start only a tiny bootstrap thread here; UI creation happens after loader lock.
        start_sonion();
    }
    return TRUE;
}
