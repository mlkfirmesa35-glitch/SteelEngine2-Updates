#include <windows.h>
#include <cstdint>
#include "Hook.h"
#include "imgui.h"
#include "imgui_impl_dx11.h"
#include "imgui_impl_win32.h"
#include "ESP.h"

fnPresent Hooks::oPresent = nullptr;

HRESULT __stdcall HookedPresent(IDXGISwapChain* pSwapChain, UINT SyncInterval, UINT Flags) {
    static bool initialized = false;

    if (!initialized) {
        ID3D11Device* pDevice = nullptr;
        if (SUCCEEDED(pSwapChain->GetDevice(__uuidof(ID3D11Device), (void**)&pDevice))) {
            ID3D11DeviceContext* pContext = nullptr;
            pDevice->GetImmediateContext(&pContext);

            ImGui::CreateContext();
            ImGui_ImplWin32_Init(GetForegroundWindow());
            ImGui_ImplDX11_Init(pDevice, pContext);

            pDevice->Release();
            pContext->Release();
            initialized = true;
        }
    }

    ImGui_ImplDX11_NewFrame();
    ImGui_ImplWin32_NewFrame();
    ImGui::NewFrame();

    ESP::Render();

    ImGui::Render();
    ImGui_ImplDX11_RenderDrawData(ImGui::GetDrawData());

    return Hooks::oPresent(pSwapChain, SyncInterval, Flags);
}

bool Hooks::Init() {
    // Coloque aqui sua lógica de Hook
    return true;
}

void Hooks::Unhook() {
    // Coloque aqui sua lógica de limpeza
}