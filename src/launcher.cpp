#include <windows.h>
#include <tlhelp32.h>
#include <shellapi.h>

#include <chrono>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>
#include <thread>

namespace {
std::wofstream logFile;

void Log(const std::wstring& message) {
    SYSTEMTIME now{};
    GetLocalTime(&now);
    wchar_t stamp[32]{};
    swprintf_s(stamp, L"[%02u:%02u:%02u] ", now.wHour, now.wMinute, now.wSecond);
    std::wcout << stamp << message << L"\n";
    if (logFile) logFile << stamp << message << L"\n";
}

void Fail(const std::wstring& message, DWORD error = GetLastError()) {
    Log(L"ERROR: " + message + (error ? L" (Windows error " + std::to_wstring(error) + L")" : L""));
    std::wcerr << L"\nSonion Launcher failed:\n" << message << L"\n";
    MessageBoxW(nullptr, message.c_str(), L"Sonion Launcher - Error", MB_OK | MB_ICONERROR);
}

bool IsMinecraftRunning() {
    HANDLE snapshot = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    if (snapshot == INVALID_HANDLE_VALUE) return false;
    PROCESSENTRY32W entry{};
    entry.dwSize = sizeof(entry);
    bool found = false;
    if (Process32FirstW(snapshot, &entry)) {
        do {
            if (_wcsicmp(entry.szExeFile, L"Minecraft.Windows.exe") == 0) {
                found = true;
                break;
            }
        } while (Process32NextW(snapshot, &entry));
    }
    CloseHandle(snapshot);
    return found;
}
}

int wmain() {
    SetConsoleTitleW(L"Sonion Launcher - Diagnostics");
    wchar_t exePath[MAX_PATH]{};
    GetModuleFileNameW(nullptr, exePath, MAX_PATH);
    const auto directory = std::filesystem::path(exePath).parent_path();
    logFile.open(directory / L"SonionLauncher.log", std::ios::out | std::ios::app);

    Log(L"Sonion Launcher starting.");
    Log(L"Launcher directory: " + directory.wstring());

    const auto dllPath = directory / L"SonionClient.dll";
    if (!std::filesystem::exists(dllPath)) {
        Log(L"WARNING: SonionClient.dll was not found beside the launcher.");
    } else {
        Log(L"Found SonionClient.dll: " + dllPath.wstring());
    }

    if (IsMinecraftRunning()) {
        Log(L"Minecraft Bedrock is already running.");
    } else {
        Log(L"Launching Minecraft using the minecraft: app protocol...");
        HINSTANCE result = ShellExecuteW(nullptr, L"open", L"minecraft:", nullptr, nullptr, SW_SHOWNORMAL);
        if (reinterpret_cast<INT_PTR>(result) <= 32) {
            Fail(L"Windows could not launch Minecraft. Check that Minecraft for Windows is installed and its minecraft: app protocol is registered.",
                 static_cast<DWORD>(reinterpret_cast<INT_PTR>(result)));
            Log(L"See SonionLauncher.log for details.");
            std::wcout << L"\nPress Enter to close...";
            std::wstring wait; std::getline(std::wcin, wait);
            return 1;
        }

        Log(L"Minecraft launch request accepted. Waiting up to 60 seconds...");
        bool started = false;
        for (int i = 0; i < 60; ++i) {
            if (IsMinecraftRunning()) { started = true; break; }
            std::this_thread::sleep_for(std::chrono::seconds(1));
        }
        if (!started) {
            Fail(L"Minecraft did not appear as Minecraft.Windows.exe within 60 seconds. It may still be starting, or the installed edition may use a different process name.", 0);
            std::wcout << L"\nPress Enter to close...";
            std::wstring wait; std::getline(std::wcin, wait);
            return 2;
        }
        Log(L"Minecraft Bedrock process detected.");
    }

    const auto overlayPath = directory / L"SonionOverlay.exe";
    if (!std::filesystem::exists(overlayPath)) {
        Fail(L"SonionOverlay.exe was not found beside SonionLauncher.exe. Extract the complete ZIP into one folder.", 0);
        return 3;
    }
    Log(L"Starting standalone Sonion overlay: " + overlayPath.wstring());
    HINSTANCE overlayResult = ShellExecuteW(nullptr, L"open", overlayPath.c_str(), nullptr, directory.c_str(), SW_SHOWNORMAL);
    if (reinterpret_cast<INT_PTR>(overlayResult) <= 32) {
        Fail(L"Windows could not start SonionOverlay.exe. Check Windows security software and file permissions.",
             static_cast<DWORD>(reinterpret_cast<INT_PTR>(overlayResult)));
        return 4;
    }
    Log(L"Overlay process launch request accepted. Press Right Shift to open or hide the menu.");

    Log(L"Launcher finished. Diagnostics saved to SonionLauncher.log.");
    std::wcout << L"\nMinecraft launch check complete. Press Enter to close...";
    std::wstring wait; std::getline(std::wcin, wait);
    return 0;
}
