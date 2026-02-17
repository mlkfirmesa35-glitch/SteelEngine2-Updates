#pragma once
#include <windows.h>
#include <cstdint>
#include <d3d11.h>

// Tipo de função que o DirectX usa para mostrar a imagem
typedef HRESULT(__stdcall* fnPresent)(IDXGISwapChain* pSwapChain, UINT SyncInterval, UINT Flags);

namespace Hooks {
    inline bool IsInitialized() {  // ADICIONE ESTA FUNÇÃO
        static bool initialized = false;
        return initialized;
    }
    extern fnPresent oPresent; // Guarda o original para o jogo não crashar
    bool Init();               // Liga o grampo
    void Unhook();             // Desliga o grampo
}