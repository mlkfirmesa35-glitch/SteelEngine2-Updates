#define _CRT_SECURE_NO_WARNINGS
#include <windows.h>
#include <iostream>
#include <thread>
#include <chrono>
#include <TlHelp32.h>
#include "Callbacks.h"
#include "D3D11Renderer.h"
#include "imgui.h"
#include "imgui_impl_dx11.h"
#include "imgui_impl_win32.h"
#include "ESP.h"
#include "ScopeTransform.h"
#include "Aimbot.h"
#include "Offsets.h"
#include "GlobalDefines.h"
#include "RendererGlobal.h"
#include "IngameHooks.h"

// ============================
// Globais
// ============================

bool g_Running = true;
bool g_MenuVisible = false;

D3D11Renderer g_Renderer;

ID3D11Device* g_pd3dDevice = NULL;
ID3D11DeviceContext* g_pd3dDeviceContext = NULL;
IDXGISwapChain* g_pSwapChain = NULL;
ID3D11RenderTargetView* g_mainRenderTargetView = NULL;
HWND g_hwnd = NULL;

// ============================
// WndProc para ImGui
// ============================

extern LRESULT ImGui_ImplWin32_WndProcHandler(HWND, UINT, WPARAM, LPARAM);

LRESULT WINAPI WndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
    if (ImGui_ImplWin32_WndProcHandler(hWnd, msg, wParam, lParam))
        return true;

    switch (msg)
    {
    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;
    }

    return DefWindowProc(hWnd, msg, wParam, lParam);
}

// ============================
// ADMIN CHECK
// ============================

bool IsAdmin() {
    BOOL isAdmin = FALSE;
    PSID adminGroup = NULL;
    SID_IDENTIFIER_AUTHORITY ntAuthority = SECURITY_NT_AUTHORITY;

    if (AllocateAndInitializeSid(&ntAuthority, 2,
        SECURITY_BUILTIN_DOMAIN_RID, DOMAIN_ALIAS_RID_ADMINS,
        0, 0, 0, 0, 0, 0, &adminGroup)) {

        CheckTokenMembership(NULL, adminGroup, &isAdmin);
        FreeSid(adminGroup);
    }

    return isAdmin == TRUE;
}

// ============================
// Get Process ID
// ============================

DWORD GetProcessId(const wchar_t* processName) {
    DWORD processId = 0;
    HANDLE hSnap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);

    if (hSnap != INVALID_HANDLE_VALUE) {
        PROCESSENTRY32W processEntry;
        processEntry.dwSize = sizeof(processEntry);

        if (Process32FirstW(hSnap, &processEntry)) {
            do {
                if (_wcsicmp(processEntry.szExeFile, processName) == 0) {
                    processId = processEntry.th32ProcessID;
                    break;
                }
            } while (Process32NextW(hSnap, &processEntry));
        }
        CloseHandle(hSnap);
    }

    return processId;
}

// ============================
// MENU
// ============================

void RenderMenu() {
    ImGui::Begin("Steel Engine", &g_MenuVisible, ImGuiWindowFlags_AlwaysAutoResize);

    ImGui::Text("Status: ACTIVE");
    ImGui::Separator();

    bool esp = CallbackManager::IsESPEnabled();
    if (ImGui::Checkbox("ESP", &esp)) {
        CallbackManager::SetESP(esp);
    }

    bool aim = CallbackManager::IsAimbotEnabled();
    if (ImGui::Checkbox("Aimbot", &aim)) {
        CallbackManager::SetAimbot(aim);
    }

    bool radar = CallbackManager::IsRadarEnabled();
    if (ImGui::Checkbox("Radar", &radar)) {
        CallbackManager::SetRadar(radar);
    }

    ImGui::Separator();
    ImGui::Text("Press END to exit");
    ImGui::Text("FPS: %.1f", ImGui::GetIO().Framerate);

    if (ESP::IsInitialized()) {
        ImGui::Text("Players: %d", ESP::GetPlayerCount());
    }

    ImGui::End();
}

// ============================
// CREATE OVERLAY
// ============================

bool CreateOverlay() {
    WNDCLASSEX wc = {
        sizeof(WNDCLASSEX),
        CS_CLASSDC,
        WndProc,
        0L,
        0L,
        GetModuleHandle(NULL),
        NULL,
        NULL,
        NULL,
        NULL,
        L"SteelEngine",
        NULL
    };

    RegisterClassEx(&wc);

    g_hwnd = CreateWindowEx(
        WS_EX_TOPMOST | WS_EX_TRANSPARENT | WS_EX_LAYERED | WS_EX_TOOLWINDOW,
        wc.lpszClassName,
        L"SteelEngine",
        WS_POPUP,
        0, 0, GetSystemMetrics(SM_CXSCREEN), GetSystemMetrics(SM_CYSCREEN),
        NULL, NULL,
        wc.hInstance,
        NULL
    );

    if (!g_hwnd)
        return false;

    SetLayeredWindowAttributes(g_hwnd, RGB(0, 0, 0), 0, LWA_COLORKEY);
    SetWindowLong(g_hwnd, GWL_EXSTYLE, WS_EX_TRANSPARENT | WS_EX_LAYERED | WS_EX_TOOLWINDOW);

    DXGI_SWAP_CHAIN_DESC sd = {};
    sd.BufferCount = 2;
    sd.BufferDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
    sd.BufferDesc.Width = GetSystemMetrics(SM_CXSCREEN);
    sd.BufferDesc.Height = GetSystemMetrics(SM_CYSCREEN);
    sd.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
    sd.OutputWindow = g_hwnd;
    sd.SampleDesc.Count = 1;
    sd.Windowed = TRUE;
    sd.SwapEffect = DXGI_SWAP_EFFECT_DISCARD;

    D3D_FEATURE_LEVEL featureLevel;
    const D3D_FEATURE_LEVEL featureLevelArray[1] = { D3D_FEATURE_LEVEL_11_0 };

    if (D3D11CreateDeviceAndSwapChain(
        NULL,
        D3D_DRIVER_TYPE_HARDWARE,
        NULL,
        0,
        featureLevelArray,
        1,
        D3D11_SDK_VERSION,
        &sd,
        &g_pSwapChain,
        &g_pd3dDevice,
        &featureLevel,
        &g_pd3dDeviceContext) != S_OK)
    {
        return false;
    }

    ID3D11Texture2D* pBackBuffer = NULL;
    g_pSwapChain->GetBuffer(0, IID_PPV_ARGS(&pBackBuffer));
    if (pBackBuffer)
    {
        g_pd3dDevice->CreateRenderTargetView(pBackBuffer, NULL, &g_mainRenderTargetView);
        pBackBuffer->Release();
    }

    // ============================
    // IMGUI INIT
    // ============================

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO(); (void)io;
    io.Fonts->AddFontDefault();
    io.Fonts->Build();
    ImGui::StyleColorsDark();

    ImGui_ImplWin32_Init(g_hwnd);
    ImGui_ImplDX11_Init(g_pd3dDevice, g_pd3dDeviceContext);

    ShowWindow(g_hwnd, SW_SHOWDEFAULT);
    UpdateWindow(g_hwnd);

    return true;
}

// ============================
// FRAME
// ============================

void BeginFrame()
{
    MSG msg;
    while (PeekMessage(&msg, NULL, 0U, 0U, PM_REMOVE))
    {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }

    ImGui_ImplDX11_NewFrame();
    ImGui_ImplWin32_NewFrame();
    ImGui::NewFrame();
}

void EndFrame()
{
    ImGui::Render();

    const float clear_color[4] = { 0.f, 0.f, 0.f, 0.f };

    g_pd3dDeviceContext->OMSetRenderTargets(1, &g_mainRenderTargetView, NULL);
    g_pd3dDeviceContext->ClearRenderTargetView(g_mainRenderTargetView, clear_color);

    ImGui_ImplDX11_RenderDrawData(ImGui::GetDrawData());

    g_pSwapChain->Present(1, 0);
}

// ============================
// DESTROY
// ============================

void DestroyOverlay()
{
    ImGui_ImplDX11_Shutdown();
    ImGui_ImplWin32_Shutdown();
    ImGui::DestroyContext();

    if (g_mainRenderTargetView) { g_mainRenderTargetView->Release(); }
    if (g_pSwapChain) { g_pSwapChain->Release(); }
    if (g_pd3dDeviceContext) { g_pd3dDeviceContext->Release(); }
    if (g_pd3dDevice) { g_pd3dDevice->Release(); }
    if (g_hwnd) { DestroyWindow(g_hwnd); }
}

// ============================
// MAIN
// ============================

int main()
{
    system("color 0a");

    std::cout << R"(
    ============================================================
    =                    STEEL ENGINE v4.0                    =
    =                   MOUSE CALLBACK EDITION                 =
    =                    ESP via Callbacks                     =
    =                  DX11 | UNDETECTED                       =
    ============================================================
    )" << std::endl;

    if (!IsAdmin()) {
        system("color c");
        std::cout << "[-] Execute como administrador!\n";
        system("pause");
        return 1;
    }

    if (!CreateOverlay()) {
        system("color c");
        std::cout << "[-] Falha ao criar overlay!\n";
        system("pause");
        return 1;
    }
    std::cout << "[+] Overlay criado com sucesso!\n";

    // ===== INICIALIZAR CALLBACKS =====
    std::cout << "\n[*] Inicializando mouse callbacks..." << std::endl;
    if (!CallbackManager::Initialize()) {
        system("color c");
        std::cout << "[-] Falha ao inicializar callbacks!\n";
        DestroyOverlay();
        system("pause");
        return 1;
    }
    std::cout << "[+] Callbacks inicializados com sucesso!\n";

    // ===== PROCURAR JOGO =====
    std::cout << "\n[*] Procurando BF2042.exe..." << std::endl;
    DWORD pid = 0;
    int attempts = 0;
    while (pid == 0 && g_Running && attempts < 30) {
        pid = GetProcessId(L"BF2042.exe");
        if (pid == 0) {
            attempts++;
            std::cout << "[*] Aguardando BF2042.exe... (tentativa " << attempts << "/30)" << std::endl;
            std::this_thread::sleep_for(std::chrono::seconds(2));
        }
    }

    if (pid == 0) {
        system("color c");
        std::cout << "[-] BF2042.exe não encontrado!\n";
        CallbackManager::Shutdown();
        DestroyOverlay();
        system("pause");
        return 1;
    }
    std::cout << "[+] BF2042.exe encontrado! PID: " << pid << std::endl;

    // ===== INICIALIZAR ESP =====
    HANDLE gameProcess = OpenProcess(PROCESS_VM_READ | PROCESS_QUERY_INFORMATION, FALSE, pid);
    if (!gameProcess) {
        system("color c");
        std::cout << "[-] Não foi possível abrir o processo do jogo! Erro: " << GetLastError() << std::endl;
        CallbackManager::Shutdown();
        DestroyOverlay();
        system("pause");
        return 1;
    }
    std::cout << "[+] Processo aberto com sucesso!\n";

    // Obter base address do jogo
    uintptr_t baseAddress = (uintptr_t)GetModuleHandle(L"BF2042.exe");
    if (baseAddress == 0) {
        // Fallback: tentar obter via ferramentas externas
        baseAddress = 0x140000000; // Base padrão do BF2042
        std::cout << "[*] Usando base address padrão: 0x" << std::hex << baseAddress << std::dec << std::endl;
    }
    else {
        std::cout << "[+] Base address: 0x" << std::hex << baseAddress << std::dec << std::endl;
    }

    if (!ESP::Initialize(gameProcess, baseAddress)) {
        system("color c");
        std::cout << "[-] Falha ao inicializar ESP!\n";
        CloseHandle(gameProcess);
        CallbackManager::Shutdown();
        DestroyOverlay();
        system("pause");
        return 1;
    }
    std::cout << "[+] ESP inicializado com sucesso!\n";

    // ===== INICIALIZAR SCOPE TRANSFORM =====
    ScopeTransform::Initialize();
    std::cout << "[+] Scope Transform inicializado!\n";

    std::cout << "\n[*] Engine pronta!" << std::endl;
    std::cout << "[+] INSERT = Menu | END = Sair\n" << std::endl;

    // ===== LOOP PRINCIPAL =====
    auto lastUpdate = std::chrono::steady_clock::now();

    while (g_Running)
    {
        BeginFrame();

        // Atualizar dados do jogo a cada 100ms
        auto now = std::chrono::steady_clock::now();
        if (std::chrono::duration_cast<std::chrono::milliseconds>(now - lastUpdate).count() > 100) {
            if (CallbackManager::IsESPEnabled()) {
                ScopeTransform::Update();
                ESP::UpdateData();
            }
            lastUpdate = now;
        }

        if (g_MenuVisible)
            RenderMenu();

        // Renderizar ESP
        if (CallbackManager::IsESPEnabled()) {
            ESP::Render();
        }

        EndFrame();

        std::this_thread::sleep_for(std::chrono::milliseconds(1));
    }

    // ===== CLEANUP =====
    std::cout << "\n[*] Encerrando..." << std::endl;

    ESP::Shutdown();
    CloseHandle(gameProcess);
    CallbackManager::Shutdown();
    DestroyOverlay();

    std::cout << "[+] Finalizado com sucesso!" << std::endl;
    std::cout << "[+] Podes fechar esta janela." << std::endl;

    std::this_thread::sleep_for(std::chrono::seconds(3));
    return 0;
}

// No seu hook do IngameConsole__preFrame: