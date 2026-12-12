#include "sonion/client.hpp"
#include <Windows.h>
#include <dwmapi.h>
#include <windowsx.h>
#include <algorithm>
#include <array>
#include <cmath>
#include <string>
#include <vector>

#pragma comment(lib, "dwmapi.lib")

namespace sonion {
namespace {
constexpr wchar_t kClassName[] = L"SonionClientOverlay";
constexpr int kPanelW = 176;
constexpr int kPanelH = 580;
constexpr int kHeaderH = 38;
constexpr int kRowH = 23;
constexpr int kPanelCount = 7;
const std::array<std::string, kPanelCount> kCategories = {
    "Combat", "Visual", "Movement", "Player", "World", "Misc", "Gui"
};
HWND g_window = nullptr;
std::array<POINT, kPanelCount> g_positions{};
std::array<bool, kPanelCount> g_visible{true,true,true,true,true,true,true};
std::vector<RECT> g_moduleRects;
std::vector<std::size_t> g_moduleIndices;
std::vector<std::pair<RECT,int>> g_reopenRects;
int g_dragPanel = -1;
POINT g_dragOffset{};
DWORD g_animStart = 0;
bool g_hotkeyRegistered = false;

COLORREF color(int r,int g,int b) { return RGB(r,g,b); }
COLORREF rainbow(double phase) {
    const double t = (GetTickCount()-g_animStart)/850.0 + phase;
    return RGB(int(127+128*sin(t)),int(127+128*sin(t+2.094)),int(127+128*sin(t+4.188)));
}
void rounded(HDC dc,const RECT& r,COLORREF fillColor,COLORREF edge,int radius=14) {
    HBRUSH b=CreateSolidBrush(fillColor); HPEN p=CreatePen(PS_SOLID,1,edge);
    HGDIOBJ ob=SelectObject(dc,b),op=SelectObject(dc,p);
    RoundRect(dc,r.left,r.top,r.right,r.bottom,radius,radius);
    SelectObject(dc,ob); SelectObject(dc,op); DeleteObject(b); DeleteObject(p);
}
void text(HDC dc,int x,int y,const std::string& value,COLORREF c,int size=12,bool bold=false) {
    HFONT f=CreateFontA(size,0,0,0,bold?FW_BOLD:FW_NORMAL,FALSE,FALSE,FALSE,
        DEFAULT_CHARSET,OUT_DEFAULT_PRECIS,CLIP_DEFAULT_PRECIS,CLEARTYPE_QUALITY,
        DEFAULT_PITCH|FF_DONTCARE,"Segoe UI");
    HGDIOBJ old=SelectObject(dc,f); SetBkMode(dc,TRANSPARENT); SetTextColor(dc,c);
    TextOutA(dc,x,y,value.c_str(),static_cast<int>(value.size()));
    SelectObject(dc,old); DeleteObject(f);
}
void fill(HDC dc,const RECT& r,COLORREF c) {
    HBRUSH b=CreateSolidBrush(c); FillRect(dc,&r,b); DeleteObject(b);
}
void draw(HDC dc,const RECT& client) {
    // Constant alpha on the layered fullscreen window dims the game behind the GUI.
    fill(dc,client,color(12,13,19));
    text(dc,30,22,"SonionClient",rainbow(0),27,true);
    text(dc,32,57,"BEDROCK  /  CLIENT MENU",color(164,170,190),10,true);
    text(dc,client.right-260,30,"RIGHT SHIFT  •  CLOSE MENU",color(185,190,205),11,true);

    g_moduleRects.clear(); g_moduleIndices.clear(); g_reopenRects.clear();
    const auto& modules=Client::instance().modules();
    for(int c=0;c<kPanelCount;++c) {
        if(!g_visible[c]) continue;
        const int x=g_positions[c].x,y=g_positions[c].y;
        RECT panel{x,y,x+kPanelW,y+kPanelH};
        rounded(dc,panel,color(29,31,41),color(66,70,88),17);
        RECT header{x+1,y+1,x+kPanelW-1,y+kHeaderH};
        rounded(dc,header,color(43,46,60),color(43,46,60),16);
        text(dc,x+13,y+12,kCategories[c],color(245,246,252),13,true);
        RECT close{x+kPanelW-31,y+7,x+kPanelW-9,y+29};
        rounded(dc,close,color(73,48,58),color(100,62,75),8);
        text(dc,close.left+7,close.top+3,"x",color(255,160,174),13,true);
        int row=0;
        for(std::size_t i=0;i<modules.size();++i) {
            if(modules[i].category!=kCategories[c]) continue;
            const int ry=y+kHeaderH+8+row*kRowH;
            RECT hit{x+8,ry,x+kPanelW-8,ry+20};
            g_moduleRects.push_back(hit); g_moduleIndices.push_back(i);
            const bool on=modules[i].enabled;
            rounded(dc,hit,on?color(43,82,75):color(39,42,53),
                on?color(66,145,122):color(53,57,72),8);
            text(dc,x+16,ry+4,modules[i].name,on?color(245,255,250):color(190,194,207),10,on);
            text(dc,x+kPanelW-43,ry+4,on?"ON":"OFF",
                on?color(120,238,181):color(133,140,158),9,true);
            ++row;
        }
    }
    // Closed category tabs remain available to reopen their panels.
    int chipX=30;
    for(int c=0;c<kPanelCount;++c) if(!g_visible[c]) {
        RECT chip{chipX,client.bottom-48,chipX+92,client.bottom-17};
        rounded(dc,chip,color(43,46,60),color(83,88,108),10);
        text(dc,chip.left+10,chip.top+9,kCategories[c],color(228,232,244),10,true);
        g_reopenRects.push_back({chip,c}); chipX+=100;
    }
    text(dc,30,client.bottom-16,"Drag panel headers  •  Click modules to toggle  •  Close panels with x",
        color(130,137,156),10);
}
LRESULT CALLBACK wndproc(HWND hwnd,UINT msg,WPARAM wp,LPARAM lp) {
    switch(msg) {
    case WM_PAINT: {
        PAINTSTRUCT ps{}; HDC dc=BeginPaint(hwnd,&ps); RECT r{}; GetClientRect(hwnd,&r);
        draw(dc,r); EndPaint(hwnd,&ps); return 0;
    }
    case WM_ERASEBKGND: return 1;
    case WM_TIMER: InvalidateRect(hwnd,nullptr,FALSE); return 0;
    case WM_HOTKEY:
        if(wp==1) { ShowWindow(hwnd,IsWindowVisible(hwnd)?SW_HIDE:SW_SHOW); if(IsWindowVisible(hwnd)) SetForegroundWindow(hwnd); return 0; }
        break;
    case WM_LBUTTONDOWN: {
        POINT p{GET_X_LPARAM(lp),GET_Y_LPARAM(lp)};
        for(const auto& item:g_reopenRects) if(PtInRect(&item.first,p)) {
            g_visible[item.second]=true; InvalidateRect(hwnd,nullptr,FALSE); return 0;
        }
        for(int c=0;c<kPanelCount;++c) if(g_visible[c]) {
            int x=g_positions[c].x,y=g_positions[c].y;
            RECT close{x+kPanelW-34,y,x+kPanelW,y+kHeaderH};
            RECT header{x,y,x+kPanelW,y+kHeaderH};
            if(PtInRect(&close,p)) { g_visible[c]=false; InvalidateRect(hwnd,nullptr,FALSE); return 0; }
            if(PtInRect(&header,p)) { g_dragPanel=c; g_dragOffset={p.x-x,p.y-y}; SetCapture(hwnd); return 0; }
        }
        for(std::size_t i=0;i<g_moduleRects.size();++i) if(PtInRect(&g_moduleRects[i],p)) {
            Client::instance().toggle_module(g_moduleIndices[i]); InvalidateRect(hwnd,nullptr,FALSE); return 0;
        }
        return 0;
    }
    case WM_MOUSEMOVE:
        if(g_dragPanel>=0 && (wp&MK_LBUTTON)) {
            g_positions[g_dragPanel]={GET_X_LPARAM(lp)-g_dragOffset.x,GET_Y_LPARAM(lp)-g_dragOffset.y};
            InvalidateRect(hwnd,nullptr,FALSE); return 0;
        }
        break;
    case WM_LBUTTONUP:
        if(g_dragPanel>=0) { g_dragPanel=-1; ReleaseCapture(); return 0; }
        break;
    case WM_DESTROY:
        if(g_hotkeyRegistered) UnregisterHotKey(hwnd,1);
        g_window=nullptr; PostQuitMessage(0); return 0;
    }
    return DefWindowProcW(hwnd,msg,wp,lp);
}
}

Client& Client::instance(){ static Client c; return c; }
void Client::initialize(){
    if(initialized_) return;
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
    initialized_=true;
}
const std::vector<Module>& Client::modules() const noexcept{return modules_;}
bool Client::toggle_module(std::size_t i){if(i>=modules_.size())return false;modules_[i].enabled=!modules_[i].enabled;return true;}
bool Client::set_enabled(const std::string& n,bool e){
    auto it=std::find_if(modules_.begin(),modules_.end(),[&](const Module&m){return m.name==n;});
    if(it==modules_.end())return false;it->enabled=e;return true;
}
void Client::run_overlay(){
    initialize();
    if(g_window){ShowWindow(g_window,SW_SHOW);return;}
    g_animStart=GetTickCount();
    const int sw=GetSystemMetrics(SM_CXSCREEN),sh=GetSystemMetrics(SM_CYSCREEN);
    const int gap=std::max(2,(sw-48-kPanelW*kPanelCount)/(kPanelCount-1));
    for(int i=0;i<kPanelCount;++i) g_positions[i]={24+i*(kPanelW+gap),105};
    WNDCLASSEXW wc{sizeof(wc)}; wc.lpfnWndProc=wndproc; wc.hInstance=GetModuleHandleW(nullptr);
    wc.lpszClassName=kClassName; wc.hCursor=LoadCursorW(nullptr,MAKEINTRESOURCEW(32512));
    RegisterClassExW(&wc);
    g_window=CreateWindowExW(WS_EX_TOPMOST|WS_EX_TOOLWINDOW|WS_EX_LAYERED,kClassName,
        L"SonionClient",WS_POPUP,0,0,sw,sh,nullptr,nullptr,wc.hInstance,nullptr);
    if(!g_window)return;
    SetLayeredWindowAttributes(g_window,0,218,LWA_ALPHA);
    DWM_BLURBEHIND bb{}; bb.dwFlags=DWM_BB_ENABLE; bb.fEnable=TRUE;
    DwmEnableBlurBehindWindow(g_window,&bb);
    g_hotkeyRegistered=RegisterHotKey(g_window,1,MOD_NOREPEAT,VK_RSHIFT)!=FALSE;
    SetTimer(g_window,1,33,nullptr);
    // Keep the overlay hidden until Right Shift is pressed.
    ShowWindow(g_window,SW_HIDE);
    MSG m{}; while(GetMessageW(&m,nullptr,0,0)>0){TranslateMessage(&m);DispatchMessageW(&m);}
}
}
