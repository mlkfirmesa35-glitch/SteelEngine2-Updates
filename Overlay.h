#pragma once
#include <windows.h>
#include <cstdint>
#include <d3d11.h>
#include "imgui.h"
#include "imgui_impl_win32.h"
#include "imgui_impl_dx11.h"

//extern IMGUI_IMPL_API LRESULT ImGui_ImplWin32_WndProcHandler(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);

namespace Overlay {
    inline HWND OverlayWindow;
    inline ID3D11Device* Device = nullptr;
    inline ID3D11DeviceContext* Context = nullptr;
    inline IDXGISwapChain* SwapChain = nullptr;
    inline ID3D11RenderTargetView* RenderTarget = nullptr;

    //bool InitWindow();
   // bool InitDirectX();
   // void StartRender();
   // void EndRender();
};
