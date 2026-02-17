#pragma once
#include <windows.h>
#include <cstdint>

namespace Globals {
    extern uintptr_t Base;
    extern int ScreenWidth;
    extern int ScreenHeight;
    extern bool menu_opened;
}

struct Config {
    bool esp_enabled = true;
    bool esp_box = true;
    bool esp_lines = false;
    float fov = 90.0f;
};

extern Config g_config; // <--- Isso resolve o erro do g_config