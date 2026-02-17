#pragma once
#include <windows.h>
#include <cstdint>

class CallbackManager {
private:
    // TODOS os membros devem ser estáticos
    static HHOOK hMouseHook;
    static HHOOK hKeyboardHook;
    static bool espEnabled;
    static bool aimbotEnabled;

    static LRESULT CALLBACK MouseProc(int nCode, WPARAM wParam, LPARAM lParam);
    static LRESULT CALLBACK KeyboardProc(int nCode, WPARAM wParam, LPARAM lParam);

public:
    static bool Initialize();
    static void Shutdown();

    static void SetESP(bool enabled) { espEnabled = enabled; }
    static void SetAimbot(bool enabled) { aimbotEnabled = enabled; }

    static bool IsESPEnabled() { return espEnabled; }
    static bool IsAimbotEnabled() { return aimbotEnabled; }

    static void SetRadar(bool enabled) { /* implementar */ }
    static bool IsRadarEnabled() { return false; /* implementar */ }
};