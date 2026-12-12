#include "sonion/client.hpp"
#include <algorithm>
#include <array>
#include <string>
#include <windowsx.h>

namespace sonion {
namespace {
constexpr wchar_t kWindowClass[] = L"SonionClientOverlay";
constexpr int kWindowWidth = 1120;
constexpr int kWindowHeight = 470;
constexpr int kPanelWidth = 148;
constexpr int kPanelGap = 8;
constexpr int kPanelTop = 18;
constexpr int kPanelLeft = 16;
constexpr int kRowHeight = 19;
HWND g_window = nullptr;
std::vector<RECT> g_moduleRects;

COLORREF rgb(int r, int g, int b) { return RGB(r, g, b); }

void draw_text(HDC dc, int x, int y, const std::string& value, COLORREF color, int size = 12, bool bold = false) {
    HFONT font = CreateFontA(size, 0, 0, 0, bold ? FW_BOLD : FW_NORMAL, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY,
        DEFAULT_PITCH | FF_DONTCARE, "Segoe UI");
    auto old = SelectObject(dc, font);
    SetBkMode(dc, TRANSPARENT);
    SetTextColor(dc, color);
    TextOutA(dc, x, y, value.c_str(), static_cast<int>(value.size()));
    SelectObject(dc, old);
    DeleteObject(font);
}

void fill(HDC dc, const RECT& r, COLORREF color) {
    HBRUSH brush = CreateSolidBrush(color);
    FillRect(dc, &r, brush);
    DeleteObject(brush);
}

LRESULT CALLBACK window_proc(HWND hwnd, UINT message, WPARAM wparam, LPARAM lparam) {
    switch (message) {
    case WM_PAINT: {
        PAINTSTRUCT ps{};
        HDC dc = BeginPaint(hwnd, &ps);
        RECT client{}; GetClientRect(hwnd, &client);
        fill(dc, client, rgb(22, 23, 27));
        draw_text(dc, 17, 3, "SonionClient", rgb(238, 238, 242), 13, true);
        draw_text(dc, 850, 4, "RIGHT SHIFT  Open/Hide    ESC  Close", rgb(155, 158, 168), 11);

        g_moduleRects.clear();
        const std::array<std::string, 7> categories = {
            "Combat", "Visual", "Movement", "Player", "World", "Misc", "Gui"
        };
        const auto& modules = Client::instance().modules();
        for (std::size_t c = 0; c < categories.size(); ++c) {
            const int x = kPanelLeft + static_cast<int>(c) * (kPanelWidth + kPanelGap);
            RECT panel{x, kPanelTop + 17, x + kPanelWidth, kWindowHeight - 12};
            fill(dc, panel, rgb(37, 38, 43));
            RECT header{x, kPanelTop + 17, x + kPanelWidth, kPanelTop + 45};
            fill(dc, header, rgb(48, 50, 57));
            draw_text(dc, x + 12, kPanelTop + 25, categories[c], rgb(245, 245, 248), 12, true);
            int row = 0;
            for (std::size_t i = 0; i < modules.size(); ++i) {
                if (modules[i].category != categories[c]) continue;
                const int y = kPanelTop + 51 + row * kRowHeight;
                RECT hit{x + 5, y - 2, x + kPanelWidth - 5, y + 16};
                g_moduleRects.push_back(hit);
                const COLORREF textColor = modules[i].enabled ? rgb(255, 255, 255) : rgb(174, 177, 185);
                draw_text(dc, x + 12, y, modules[i].name, textColor, 11, modules[i].enabled);
                draw_text(dc, x + kPanelWidth - 21, y, modules[i].enabled ? "[x]" : "[ ]",
                    modules[i].enabled ? rgb(100, 210, 145) : rgb(115, 118, 128), 10, true);
                ++row;
            }
        }
        draw_text(dc, 18, kWindowHeight - 22, "UI prototype: module toggles are configuration only; game features are not connected yet.",
            rgb(135, 139, 149), 10);
        EndPaint(hwnd, &ps);
        return 0;
    }
    case WM_LBUTTONDOWN: {
        POINT point{GET_X_LPARAM(lparam), GET_Y_LPARAM(lparam)};
        const auto& modules = Client::instance().modules();
        std::size_t visibleIndex = 0;
        for (std::size_t i = 0; i < modules.size(); ++i) {
            const auto& cats = modules[i].category;
            (void)cats;
        }
        const std::array<std::string, 7> categories = {
            "Combat", "Visual", "Movement", "Player", "World", "Misc", "Gui"
        };
        for (const auto& category : categories) {
            for (std::size_t i = 0; i < modules.size(); ++i) {
                if (modules[i].category != category) continue;
                if (visibleIndex < g_moduleRects.size() &&
                    PtInRect(&g_moduleRects[visibleIndex], point)) {
                    Client::instance().toggle_module(i);
                    InvalidateRect(hwnd, nullptr, TRUE);
                    return 0;
                }
                ++visibleIndex;
            }
        }
        return 0;
    }
    case WM_KEYDOWN:
        if (wparam == VK_RSHIFT) { ShowWindow(hwnd, IsWindowVisible(hwnd) ? SW_HIDE : SW_SHOW); return 0; }
        if (wparam == VK_ESCAPE) { DestroyWindow(hwnd); return 0; }
        break;
    case WM_DESTROY:
        g_window = nullptr;
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcW(hwnd, message, wparam, lparam);
}
}

Client& Client::instance() {
    static Client client;
    return client;
}

void Client::initialize() {
    if (initialized_) return;
    modules_ = {
        {"Aimbot","Combat"}, {"AntiCrystal","Combat"}, {"AutoClicker","Combat"}, {"BowAimbot","Combat"}, {"BowSpam","Combat"},
        {"Criticals","Combat"}, {"CrystalAura","Combat"}, {"GhostHand","Combat"},
        {"Hitbox","Combat"}, {"InfiniteAura","Combat"}, {"KillAura","Combat"},
        {"Reach","Combat"}, {"TargetHUD","Combat"}, {"Team","Combat"}, {"TriggerBot","Combat"},
        {"BlockOutline","Visual"}, {"BoneESP","Visual"}, {"Breadcrumbs","Visual"},
        {"CameraNoClip","Visual"}, {"ChestESP","Visual"}, {"CustomSky","Visual"},
        {"DVOLogo","Visual"}, {"ESP","Visual"}, {"EntityDespawn","Visual"},
        {"FreeLook","Visual"}, {"FullBright","Visual"}, {"NameTags","Visual"},
        {"NoRender","Visual"}, {"Tracer","Visual"}, {"TrueSight","Visual"},
        {"ViewModel","Visual"}, {"Waypoints","Visual"}, {"Zoom","Visual"},
        {"AirJump","Movement"}, {"AntiVoid","Movement"}, {"AutoSneak","Movement"},
        {"AutoSprint","Movement"}, {"BHop","Movement"}, {"ElytraFly","Movement"},
        {"FastLadder","Movement"}, {"FastStop","Movement"}, {"Fly","Movement"},
        {"FlyBoost","Movement"}, {"HighJump","Movement"}, {"InventoryMove","Movement"},
        {"Jesus","Movement"}, {"Jetpack","Movement"}, {"NoClip","Movement"},
        {"NoFall","Movement"}, {"NoSlowDown","Movement"}, {"Phase","Movement"},
        {"Speed","Movement"}, {"Spider","Movement"}, {"Step","Movement"},
        {"ToggleSneak","Movement"}, {"Velocity","Movement"},
        {"AntiEffect","Player"}, {"AutoArmor","Player"}, {"AutoEat","Player"},
        {"AutoReconnect","Player"}, {"AutoRespawn","Player"}, {"AutoTotem","Player"},
        {"Blink","Player"}, {"ClickTP","Player"}, {"Damage","Player"},
        {"Derp","Player"}, {"FastEat","Player"}, {"FastThrow","Player"},
        {"HealthCheck","Player"}, {"InvCleaner","Player"}, {"Javlin","Player"},
        {"MidClick","Player"}, {"NBT","Player"}, {"NoFire","Player"},
        {"NoSwing","Player"}, {"Offhand","Player"},
        {"AutoFish","World"}, {"AutoMine","World"}, {"ChestAura","World"},
        {"ChestStealer","World"}, {"EntityESP","World"}, {"EntitySpeed","World"},
        {"Fucker","World"}, {"InstantBreak","World"}, {"Nuker","World"},
        {"Scaffold","World"}, {"Surround","World"}, {"Tower","World"}, {"Xray","World"},
        {"Chat","Misc"}, {"Crasher","Misc"}, {"CustomSkin","Misc"},
        {"Desync","Misc"}, {"DeviceIDSpoofer","Misc"}, {"Disable","Misc"},
        {"EditionFaker","Misc"}, {"Freecam","Misc"}, {"MurderTool","Misc"},
        {"NoBlock","Misc"}, {"NoPaintingCrash","Misc"}, {"ShulkerNesting","Misc"},
        {"SkinStealer","Misc"}, {"Spammer","Misc"}, {"Timer","Misc"},
        {"ArmorHUD","Gui"}, {"ArrayList","Gui"}, {"ChatGUI","Gui"},
        {"Compass","Gui"}, {"HUD","Gui"}, {"HudEditor","Gui"},
        {"InventoryViewer","Gui"}, {"Keystrokes","Gui"}, {"Radar","Gui"},
        {"TabGUI","Gui"}, {"Watermark","Gui"}
    };
    initialized_ = true;
}

const std::vector<Module>& Client::modules() const noexcept { return modules_; }

bool Client::toggle_module(std::size_t index) {
    if (index >= modules_.size()) return false;
    modules_[index].enabled = !modules_[index].enabled;
    return true;
}

bool Client::set_enabled(const std::string& name, bool enabled) {
    const auto it = std::find_if(modules_.begin(), modules_.end(),
        [&](const Module& module) { return module.name == name; });
    if (it == modules_.end()) return false;
    it->enabled = enabled;
    return true;
}

void Client::run_overlay() {
    initialize();
    if (g_window) { ShowWindow(g_window, SW_SHOW); SetForegroundWindow(g_window); return; }
    WNDCLASSEXW wc{sizeof(WNDCLASSEXW)};
    wc.lpfnWndProc = window_proc;
    wc.hInstance = GetModuleHandleW(nullptr);
    wc.lpszClassName = kWindowClass;
    wc.hCursor = LoadCursorW(nullptr, MAKEINTRESOURCEW(32512));
    wc.hbrBackground = reinterpret_cast<HBRUSH>(COLOR_WINDOW + 1);
    RegisterClassExW(&wc);
    g_window = CreateWindowExW(WS_EX_TOPMOST | WS_EX_TOOLWINDOW, kWindowClass,
        L"Sonion Client", WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU,
        80, 80, kWindowWidth, kWindowHeight, nullptr, nullptr, wc.hInstance, nullptr);
    if (!g_window) return;
    ShowWindow(g_window, SW_SHOW);
    UpdateWindow(g_window);

    // Register Right Shift globally so it works while Minecraft has focus.
    const bool hotkeyRegistered = RegisterHotKey(nullptr, 1, MOD_NOREPEAT, VK_RSHIFT) != FALSE;
    MSG msg{};
    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        if (msg.message == WM_HOTKEY && msg.wParam == 1) {
            ShowWindow(g_window, IsWindowVisible(g_window) ? SW_HIDE : SW_SHOW);
            if (IsWindowVisible(g_window)) SetForegroundWindow(g_window);
            continue;
        }
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }
    if (hotkeyRegistered) UnregisterHotKey(nullptr, 1);
}
}
