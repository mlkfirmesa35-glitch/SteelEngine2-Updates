#include <windows.h>
#include <cstdint>
#include "Callbacks.h"
#include <iostream>

// Definição dos membros estáticos (OBRIGATÓRIO)
HHOOK CallbackManager::hMouseHook = NULL;
HHOOK CallbackManager::hKeyboardHook = NULL;
bool CallbackManager::espEnabled = false;
bool CallbackManager::aimbotEnabled = false;

// Variável global do menu (declarada no Main.cpp)
extern bool g_MenuVisible;

LRESULT CALLBACK CallbackManager::MouseProc(int nCode, WPARAM wParam, LPARAM lParam) {
    // Processa eventos do mouse aqui (futuramente)
    return CallNextHookEx(NULL, nCode, wParam, lParam);
}

LRESULT CALLBACK CallbackManager::KeyboardProc(int nCode, WPARAM wParam, LPARAM lParam) {
    if (nCode >= 0 && (wParam == WM_KEYDOWN || wParam == WM_SYSKEYDOWN)) {
        KBDLLHOOKSTRUCT* kbStruct = (KBDLLHOOKSTRUCT*)lParam;

        // Tecla INSERT - abre/fecha menu
        if (kbStruct->vkCode == VK_INSERT) {
            g_MenuVisible = !g_MenuVisible;
            return 1; // Consome a tecla para não passar para outros programas
        }

        // Tecla END - sai do programa
        if (kbStruct->vkCode == VK_END) {
            PostQuitMessage(0);
            return 1;
        }

        // Teclas F1-F4 para atalhos rápidos (opcional)
        switch (kbStruct->vkCode) {
        case VK_F1:
            espEnabled = !espEnabled;
            std::cout << "[ESP] " << (espEnabled ? "ON" : "OFF") << std::endl;
            break;
        case VK_F2:
            aimbotEnabled = !aimbotEnabled;
            std::cout << "[AIMBOT] " << (aimbotEnabled ? "ON" : "OFF") << std::endl;
            break;
        }
    }
    return CallNextHookEx(NULL, nCode, wParam, lParam);
}

bool CallbackManager::Initialize() {
    HINSTANCE hInst = GetModuleHandle(NULL);

    // Instala hook de mouse de baixo nível
    hMouseHook = SetWindowsHookEx(WH_MOUSE_LL, MouseProc, hInst, 0);
    if (!hMouseHook) {
        std::cout << "[!] Mouse hook failed: " << GetLastError() << std::endl;
        return false;
    }

    // Instala hook de teclado de baixo nível
    hKeyboardHook = SetWindowsHookEx(WH_KEYBOARD_LL, KeyboardProc, hInst, 0);
    if (!hKeyboardHook) {
        std::cout << "[!] Keyboard hook failed: " << GetLastError() << std::endl;
        UnhookWindowsHookEx(hMouseHook);
        hMouseHook = NULL;
        return false;
    }

    std::cout << "[?] Callbacks initialized successfully" << std::endl;
    return true;
}

void CallbackManager::Shutdown() {
    if (hKeyboardHook) {
        UnhookWindowsHookEx(hKeyboardHook);
        hKeyboardHook = NULL;
    }
    if (hMouseHook) {
        UnhookWindowsHookEx(hMouseHook);
        hMouseHook = NULL;
    }
}