// Aimbot.h
#pragma once
#include <windows.h>
#include <vector>
#include <cmath>
#include "ESP.h"
#include "MathTypes.h"
#include "CircularBuffer.h"
#include "Prediction.h"
#include "GlobalDefines.h"  // IMPORTANTE: incluir GlobalDefines.h

// REMOVA AS LINHAS 36-41 (a definição de INTERNAL_DATA)
// Ela NÃO deve estar aqui

struct AimbotConfig {
    bool enabled;
    bool silent;
    bool visibleOnly;
    bool ignoreTeammates;
    float smoothness;
    float fov;
    float maxDistance;
    int aimKey;
    int aimBone;

    AimbotConfig() {
        enabled = false;
        silent = false;
        visibleOnly = true;
        ignoreTeammates = true;
        smoothness = 4.0f;
        fov = 200.0f;
        maxDistance = 300.0f;
        aimKey = VK_MENU;
        aimBone = 0;
    }
};

class Aimbot {
private:
    static AimbotConfig config;
    static Vector3 currentTarget;
    static int currentTargetIndex;
    static float targetDistance;
    static Vector2 targetScreenPos;
    static bool hasTarget;

    static Vector4Buffer mouseHistory;
    static Vector4Buffer aimPointHistory;

public:
    static void Initialize();
    static void Update();
    static void Render();
    static void Shutdown();

    static int FindBestTarget();
    static bool IsValidTarget(const PlayerData& player);
    static float CalculateFovDistance(const Vector2& targetPos);

    static void AimAtTarget(int targetIndex);
    static void AimAtTargetSmooth(int targetIndex);
    static void SilentAim(int targetIndex);

    static void MoveMouseSmooth(float targetX, float targetY);
    static void MoveMouseInstant(float targetX, float targetY);

    static void SetConfig(const AimbotConfig& newConfig) { config = newConfig; }
    static AimbotConfig& GetConfig() { return config; }
    static bool HasTarget() { return hasTarget; }
    static Vector3 GetTargetPosition() { return currentTarget; }
    static int GetTargetIndex() { return currentTargetIndex; }

    static void OnFrameUpdate(float deltaTime);
};