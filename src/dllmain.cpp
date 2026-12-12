#include "sonion/client.hpp"
#include "sonion/log.hpp"
#include "sonion/render_probe.hpp"
#include <Windows.h>
#include <atomic>
#include <cstdio>
#include <exception>
#include <string>

#if defined(SONION_BUILD_DLL)
#define SONION_API extern "C" __declspec(dllexport)
#else
#define SONION_API extern "C"
#endif

namespace {
std::atomic_bool g_started{false};

DWORD WINAPI sonion_initialize(void*) noexcept {
    sonion::logging::info("Initialization thread started.");
    try {
        // Runs inside the Minecraft process after the loader lock is released.
        sonion::logging::info("Initializing Sonion module registry.");
        sonion::render::log_environment();
        sonion::Client::instance().initialize();
        sonion::logging::info("Sonion initialization completed. No in-game renderer/input hook is active yet.");
    } catch (const std::exception& exception) {
        sonion::logging::error(exception.what());
        g_started.store(false);
        return 1;
    } catch (...) {
        sonion::logging::error("Unknown exception during Sonion initialization.");
        g_started.store(false);
        return 1;
    }
    g_started.store(false);
    return 0;
}

bool start_sonion() noexcept {
    bool expected = false;
    if (!g_started.compare_exchange_strong(expected, true)) {
        sonion::logging::info("Initialization request ignored: initialization is already running.");
        return true;
    }
    HANDLE thread = CreateThread(nullptr, 0, sonion_initialize, nullptr, 0, nullptr);
    if (!thread) {
        const DWORD error = GetLastError();
        char message[128]{};
        sprintf_s(message, "CreateThread failed with Windows error %lu.", error);
        OutputDebugStringA(message);
        g_started.store(false);
        return false;
    }
    CloseHandle(thread);
    return true;
}
}

SONION_API unsigned int SonionGetVersion() noexcept { return 0x00010000; }
SONION_API bool SonionInitialize() noexcept {
    sonion::logging::info("SonionInitialize export called.");
    return start_sonion();
}

BOOL APIENTRY DllMain(HMODULE module, DWORD reason, LPVOID) {
    if (reason == DLL_PROCESS_ATTACH) {
        DisableThreadLibraryCalls(module);
        OutputDebugStringA("[SonionClient] DLL_PROCESS_ATTACH received. Starting initialization.\n");
        start_sonion();
    }
    return TRUE;
}
