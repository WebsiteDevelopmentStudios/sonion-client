#include "sonion/render_probe.hpp"
#include "sonion/log.hpp"
#include <Windows.h>
#include <string>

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
    logging::info(module ? label : (std::string(label) + " not loaded").c_str());
}
}

void log_environment() noexcept {
    logging::info("Probing host graphics environment; this probe does not install hooks.");
    report_module(L"dxgi.dll", "DXGI runtime loaded.");
    report_module(L"d3d11.dll", "Direct3D 11 runtime loaded.");
    report_module(L"d3d12.dll", "Direct3D 12 runtime loaded.");
    report_module(L"d3d9.dll", "Direct3D 9 runtime loaded.");

    WindowSearch search{GetCurrentProcessId(), nullptr};
    EnumWindows(find_process_window, reinterpret_cast<LPARAM>(&search));
    if (!search.visible_window) {
        logging::info("No visible top-level window for the current process was found.");
        return;
    }

    wchar_t title[256]{};
    wchar_t class_name[256]{};
    GetWindowTextW(search.visible_window, title, static_cast<int>(std::size(title)));
    GetClassNameW(search.visible_window, class_name, static_cast<int>(std::size(class_name)));

    char message[640]{};
    sprintf_s(message, "Host window found (HWND=%p, title length=%zu, class length=%zu).",
        static_cast<void*>(search.visible_window), wcslen(title), wcslen(class_name));
    logging::info(message);
}
}
