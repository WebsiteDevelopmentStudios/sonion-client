#include "sonion/log.hpp"
#include <Windows.h>
#include <cstdio>
#include <cstring>
#include <mutex>
#include <string>

namespace sonion::logging {
namespace {
std::mutex g_log_mutex;

std::wstring log_path() {
    wchar_t local_app_data[MAX_PATH]{};
    const DWORD length = GetEnvironmentVariableW(L"LOCALAPPDATA", local_app_data, MAX_PATH);
    if (length == 0 || length >= MAX_PATH) return {};
    std::wstring directory(local_app_data, length);
    directory += L"\\SonionClient";
    if (!CreateDirectoryW(directory.c_str(), nullptr) && GetLastError() != ERROR_ALREADY_EXISTS) return {};
    return directory + L"\\sonion.log";
}

void write(const char* level, const char* message) noexcept {
    const char* safe_message = message ? message : "(null)";
    char line[2048]{};
    SYSTEMTIME now{};
    GetLocalTime(&now);
    const int count = sprintf_s(line, sizeof(line),
        "[%04u-%02u-%02u %02u:%02u:%02u.%03u] [%s] %s\r\n",
        now.wYear, now.wMonth, now.wDay, now.wHour, now.wMinute,
        now.wSecond, now.wMilliseconds, level, safe_message);
    if (count <= 0) return;

    OutputDebugStringA(line);
    std::lock_guard<std::mutex> lock(g_log_mutex);
    const std::wstring path = log_path();
    if (path.empty()) return;
    HANDLE file = CreateFileW(path.c_str(), FILE_APPEND_DATA,
        FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr, OPEN_ALWAYS,
        FILE_ATTRIBUTE_NORMAL, nullptr);
    if (file == INVALID_HANDLE_VALUE) return;
    DWORD written = 0;
    WriteFile(file, line, static_cast<DWORD>(count), &written, nullptr);
    CloseHandle(file);
}
}

void info(const char* message) noexcept { write("INFO", message); }
void error(const char* message) noexcept { write("ERROR", message); }
}
