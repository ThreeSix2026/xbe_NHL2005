#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

#include "app/app.h"
#include "core/input.h"
#include "app/panel.h"
#include "game_names.h"

namespace {

// aspect ratio row on the F10 panel: off shows 4:3 with black bars, on stretches to 16:9
bool g_stretch = false;

float FrameShape() { return g_stretch ? 16.0f / 9.0f : 4.0f / 3.0f; }

void AddAspectRow() {
    app::panel::Rows rows{};
    rows.after = "DISPLAY MODE";
    rows.draw = [] {
        if (app::panel::OptionRow("ASPECT RATIO", g_stretch ? "STRETCH" : "4:3")) {
            g_stretch = !g_stretch;
            app::Save();
        }
    };
    rows.restore = [] { g_stretch = false; };
    app::panel::AddRows(rows);
}

// controller exit: hold Back + Start for 3 seconds, the same as closing the window
HWND g_hwnd = nullptr;

void KeepWindow(void* hwnd) { g_hwnd = static_cast<HWND>(hwnd); }

// Y is an analog button on the Xbox pad; this is the one line to confirm against core/input.h
bool YHeld(const input::Pad& pad) { return pad.analog[3] > 0x40; }

// hold Back and press Y for one second: opens or closes the F10 panel
void MenuCombo(int port, input::Pad& pad) {
    static ULONGLONG since[4] = {};
    static bool fired[4] = {};
    if (port < 0 || port > 3) return;
    bool held = pad.connected && (pad.buttons & 0x20) && YHeld(pad);
    if (!held) {
        since[port] = 0;
        fired[port] = false;
    } else if (!since[port]) {
        since[port] = GetTickCount64();
    } else if (!fired[port] && GetTickCount64() - since[port] >= 1000) {
        fired[port] = true;  // once per hold
        app::panel::Toggle();
    }
}


void ExitCombo(int port, input::Pad& pad) {
    MenuCombo(port, pad);
    static ULONGLONG since[4] = {};
    constexpr unsigned kStartBack = 0x10 | 0x20;
    if (port >= 0 && port < 4) {
        if (!pad.connected || (pad.buttons & kStartBack) != kStartBack) {
            since[port] = 0;
        } else if (!since[port]) {
            since[port] = GetTickCount64();
        } else if (g_hwnd && GetTickCount64() - since[port] >= 3000) {
            since[port] = GetTickCount64();
            PostMessageW(g_hwnd, WM_CLOSE, 0, 0);
        }
    }
    app::panel::Pad(port, pad);
}

}  // namespace

// what the runtime asks of the game; strings must be set, hooks may stay null
// GAME_TITLE, GAME_EXE and GAME_XBE come from config/game.toml, L"" makes them wide
const app::GameInfo app::kGame = {
    .title = L"" GAME_TITLE " - XBE Recomp",        // window and splash
    .short_title = L"" GAME_TITLE " - XBE Recomp",  // message boxes
    .name = L"" GAME_EXE,                 // window classes, crash dumps, handover event
    .log = GAME_EXE,                      // log file prefix
    .settings = "settings.toml",          // settings file beside the exe
    .splash = L"splash",                  // optional splash.png or splash.bmp beside the exe
    .missing = L"Put the game in the assets folder: its disc image (.iso), or " GAME_XBE " with its folders beside it.",
    .images = {{GAME_XBE, GAME_EXE}},     // each recompiled xbe and its exe, for title launches
    .options = {{"stretch", &g_stretch, nullptr}},// game settings kept in the settings file
    .load = nullptr,                      // reads more from the settings file's toml::table
    .save = nullptr,                      // writes more into it
    .init = AddAspectRow,                 // after the settings load, before the window and boot
    .loaded = nullptr,                    // image in memory, before its entry point runs
    .window = KeepWindow,                 // the game window is up
    .message = app::panel::Message,       // window messages first; true takes one
    .ui = app::panel::Draw,               // ImGui drawing each frame, the settings panel on F10
    .pad = ExitCombo,                     // changes a polled pad
    .rumble = nullptr,                    // changes a rumble before it is set
    .frame_aspect = FrameShape,           // the shape the frame is shown at
    .title_frame_rate = true,             // no faster than the game asks for, drop it once its speed is proven above
};
