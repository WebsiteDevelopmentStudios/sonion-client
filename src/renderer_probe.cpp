#include "sonion/render_probe.hpp"
#include "sonion/log.hpp"
#include <Windows.h>
#include <cstdio>

namespace sonion::render {
namespace {
struct WindowSearch {
    DWORD process_id;
    HWND visible_window;
};

BOOL CALLBACK find_process_window(HWND window, LPARAM parameter) {
    auto* search = reinterpret_cast<WindowSearch*>(parameter);
    DWORD owner = 0;
    GetWindowThreadProcessId(window, &owner);
    if (owner == search->process_id && IsWindowVisible(window) && GetWindow(window, GW_OWNER) == nullptr) {
        search->visible_window = window;
        return FALSE;
    }
    return TRUE;
}

void report_module(const wchar_t* module_name, const char* label) noexcept {
    HMODULE module = GetModuleHandleW(module_name);
    char message[512]{};
    if (!module) {
        sprintf_s(message, "%s: not loaded.", label);
        logging::info(message);
        return;
    }

    wchar_t module_path[MAX_PATH]{};
    const DWORD length = GetModuleFileNameW(module, module_path, MAX_PATH);
    char utf8_path[MAX_PATH * 3]{};
    if (length > 0 && length < MAX_PATH) {
        WideCharToMultiByte(CP_UTF8, 0, module_path, -1, utf8_path,
            static_cast<int>(sizeof(utf8_path)), nullptr, nullptr);
    }
    sprintf_s(message, "%s: loaded%s%s", label,
        utf8_path[0] ? " from " : ".", utf8_path[0] ? utf8_path : "");
    logging::info(message);
}

void log_window_text(HWND window) noexcept {
    wchar_t title[256]{};
    wchar_t class_name[256]{};
    GetWindowTextW(window, title, 256);
    GetClassNameW(window, class_name, 256);

    char title_utf8[768]{};
    char class_utf8[768]{};
    WideCharToMultiByte(CP_UTF8, 0, title, -1, title_utf8,
        static_cast<int>(sizeof(title_utf8)), nullptr, nullptr);
    WideCharToMultiByte(CP_UTF8, 0, class_name, -1, class_utf8,
        static_cast<int>(sizeof(class_utf8)), nullptr, nullptr);

    char message[1800]{};
    sprintf_s(message, "Host window found (HWND=%p, title='%s', class='%s').",
        static_cast<void*>(window), title_utf8, class_utf8);
    logging::info(message);
}
}

void log_environment() noexcept {
    logging::info("Probing host graphics environment; diagnostic only, no hooks installed.");
    report_module(L"dxgi.dll", "DXGI");
    report_module(L"d3d11.dll", "Direct3D 11");
    report_module(L"d3d12.dll", "Direct3D 12");
    report_module(L"d3d9.dll", "Direct3D 9");

    WindowSearch search{GetCurrentProcessId(), nullptr};
    EnumWindows(find_process_window, reinterpret_cast<LPARAM>(&search));
    if (!search.visible_window) {
        logging::info("No visible top-level window for the current process was found.");
        return;
    }
    log_window_text(search.visible_window);
}
}
