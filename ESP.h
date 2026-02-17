#pragma once
#include <windows.h>
#include <cstdint>
#include <vector>
#include <cstdint>
#include "MathTypes.h"
#include "GameFunctions.h"

struct PlayerData {
    uintptr_t address = 0;
    Vector3 position{ 0,0,0 };
    Vector3 futurePosition{ 0,0,0 };
    float health = 0.0f;
    float maxHealth = 100.0f;
    uint32_t teamId = 0;
    float rawScreenX = 0.0f;
    float rawScreenY = 0.0f;
    float screenX = 0.0f;
    float screenY = 0.0f;
    float futureScreenX = 0.0f;
    float futureScreenY = 0.0f;
    bool isOnScreen = false;
    bool isVisible = false;
    bool isSoldier = false;
    float distance = 0.0f;
    int index = -1;
};

// Estrutura de dados interna para o hook
struct INTERNAL_DATA {
    float m_UpTime;
    float m_DeltaTime;

    INTERNAL_DATA() : m_UpTime(0), m_DeltaTime(0) {}
};

class ESP {
private:
    static HANDLE hProcess;
    static uintptr_t moduleBase;
    static std::vector<PlayerData> players;
    static bool initialized;
    static uintptr_t gameWorldPtr;
    static uintptr_t localPlayerPtr;
    static uint32_t localTeamId;
    static float engineFPS;
    static Vector3 localPlayerPos;
    static uintptr_t rendererPtr;
    static uintptr_t screenInfoPtr;
    static int screenWidth;
    static int screenHeight;
    static float fovScale;
    static SpotTypes g_SpotTypes;
    static INTERNAL_DATA g_InternalData;

    // Circular buffer para smoothing
    static std::vector<Vector4Buffer> g_PositionHistory;
    static size_t g_MaxPlayers;
    static int g_SmoothFrames;

public:
    static bool Initialize(HANDLE processHandle, uintptr_t base);
    static void UpdateData();
    static void Render();
    static void Shutdown();

    static bool ReadMemory(uintptr_t address, void* buffer, size_t size);
    static uintptr_t GetPointerAddress(uintptr_t ptr, std::vector<uint32_t> offsets);
    static bool WorldToScreen(float* worldPos, float* screenX, float* screenY);

    // Funções de posição
    static bool GetSoldierBonePosition(uintptr_t soldierEntity, uint32_t boneId, Vector3& outPos);
    static Vector3 GetVehicleCenterPosition(uintptr_t vehicleEntity);

    // Funções de visibilidade
    static bool IsEntityVisible(uintptr_t entity, bool isSoldier);
    static void SpotEntity(uintptr_t entity, int spotState);

    // Funções de timing
    static float GetEngineFPS();
    static INTERNAL_DATA* GetInternalData();
    static void UpdateFrameData(float deltaTime);

    // Funções de smoothing
    static Vector2 SmoothPosition(int playerIndex, float rawX, float rawY, float distance, int teamId);
    static void SetSmoothFrames(int frames);
    static int GetSmoothFrames() { return g_SmoothFrames; }

    // Funções de predição
    static Vector3 PredictTargetPosition(int playerIndex, const Vector3& currentPos, float futureTime);
    static void UpdateVelocityPrediction(int playerIndex, const Vector3& currentPos);

    static bool IsInitialized() { return initialized; }
    static int GetPlayerCount() { return (int)players.size(); }
    static HANDLE GetProcessHandle() { return hProcess; }
    static uintptr_t GetModuleBase() { return moduleBase; }

    // Getters adicionais para o aimbot
    static PlayerData GetPlayer(int index) {
        return (index >= 0 && index < (int)players.size()) ? players[index] : PlayerData();
    }
    static uint32_t GetLocalTeamId() { return localTeamId; }
    static Vector3 GetLocalPlayerPosition() { return localPlayerPos; }
};