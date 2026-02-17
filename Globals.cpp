#include <windows.h>
#include <cstdint>
#include "Globals.h"

namespace Globals {
    uintptr_t Base = 0;
    int ScreenWidth = 1920;
    int ScreenHeight = 1080;
    bool menu_opened = true;
}

Config g_config; // Inicializa a configuração aqui