#include "sonion/client.hpp"
#include <Windows.h>

int WINAPI wWinMain(HINSTANCE, HINSTANCE, PWSTR, int) {
    try {
        sonion::Client::instance().run_overlay();
        return 0;
    } catch (...) {
        MessageBoxW(nullptr, L"SonionClient overlay failed to start. Check Windows security software and try again.",
                    L"SonionClient - Error", MB_OK | MB_ICONERROR);
        return 1;
    }
}
