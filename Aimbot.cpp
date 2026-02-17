#include <windows.h>
#include <cstdint>
#include "Aimbot.h"
#include "ESP.h"
#include "D3D11Renderer.h"
#include <iostream>
#include <algorithm>

// Definição das variáveis estáticas
AimbotConfig Aimbot::config;
Vector3 Aimbot::currentTarget = { 0, 0, 0 };
int Aimbot::currentTargetIndex = -1;
float Aimbot::targetDistance = 0.0f;
Vector2 Aimbot::targetScreenPos = { 0, 0 };
bool Aimbot::hasTarget = false;

// Históricos para smoothing (capacidade = 5 frames)
Vector4Buffer Aimbot::mouseHistory(5);
Vector4Buffer Aimbot::aimPointHistory(5);

// ============================================================
// Initialize - Inicializa aimbot
// ============================================================

void Aimbot::Initialize() {
    std::cout << "[Aimbot] Inicializado. Tecla: " << config.aimKey
        << " | FOV: " << config.fov << std::endl;
}

// ============================================================
// OnFrameUpdate - Chamado a cada frame pelo hook
// ============================================================

void Aimbot::OnFrameUpdate(float deltaTime) {
    if (!config.enabled || !ESP::IsInitialized()) return;

    // Atualizar predições e encontrar alvo
    Update();
}

// ============================================================
// IsValidTarget - Verifica se jogador é alvo válido
// ============================================================

bool Aimbot::IsValidTarget(const PlayerData& player) {
    // Verificar se está na tela
    if (!player.isOnScreen) return false;

    // Verificar distância máxima
    if (player.distance > config.maxDistance) return false;

    // Verificar visibilidade
    if (config.visibleOnly && !player.isVisible) return false;

    // Verificar se é aliado
    if (config.ignoreTeammates && player.teamId == ESP::GetLocalTeamId()) return false;

    return true;
}

// ============================================================
// CalculateFovDistance - Calcula distância do centro da tela
// ============================================================

float Aimbot::CalculateFovDistance(const Vector2& targetPos) {
    // Obter centro da tela
    int screenWidth = GetSystemMetrics(SM_CXSCREEN);
    int screenHeight = GetSystemMetrics(SM_CYSCREEN);

    float centerX = screenWidth / 2.0f;
    float centerY = screenHeight / 2.0f;

    // Calcular distância euclidiana do centro
    float dx = targetPos.X - centerX;
    float dy = targetPos.Y - centerY;

    return sqrt(dx * dx + dy * dy);
}

// ============================================================
// FindBestTarget - Encontra o melhor alvo baseado no FOV
// ============================================================

int Aimbot::FindBestTarget() {
    int bestIndex = -1;
    float bestFov = config.fov;

    for (int i = 0; i < ESP::GetPlayerCount(); i++) {
        PlayerData player = ESP::GetPlayer(i);

        if (!IsValidTarget(player)) continue;

        // Usar posição futura para alvos em movimento
        Vector2 targetPos;
        if (config.smoothness > 5.0f) {
            // Para alta suavidade, usar posição futura
            targetPos = Vector2(player.futureScreenX, player.futureScreenY);
        }
        else {
            // Para baixa suavidade, usar posição atual
            targetPos = Vector2(player.screenX, player.screenY);
        }

        float fovDist = CalculateFovDistance(targetPos);

        // Adicionar ao histórico do ponto de mira
        aimPointHistory.Push(Vector4(targetPos.X, targetPos.Y, player.distance, 0));

        // Usar média móvel para suavizar seleção de alvo
        Vector4 smoothTarget = aimPointHistory.GetMovingAverage();
        targetPos = Vector2(smoothTarget.X, smoothTarget.Y);

        if (fovDist < bestFov) {
            bestFov = fovDist;
            bestIndex = i;
            targetScreenPos = targetPos;
            currentTarget = player.position;
            targetDistance = player.distance;

            // Usar posição futura para predição
            if (player.distance < 100.0f) {
                float futureTime = 0.05f; // 50ms para perto
                currentTarget = ESP::PredictTargetPosition(i, player.position, futureTime);
            }
            else {
                float futureTime = 0.15f; // 150ms para longe
                currentTarget = ESP::PredictTargetPosition(i, player.position, futureTime);
            }
        }
    }

    hasTarget = (bestIndex != -1);
    currentTargetIndex = bestIndex;

    return bestIndex;
}

// ============================================================
// MoveMouseInstant - Move mouse instantaneamente
// ============================================================

void Aimbot::MoveMouseInstant(float targetX, float targetY) {
    // Obter posição atual do mouse
    POINT currentPos;
    GetCursorPos(&currentPos);

    // Calcular movimento necessário
    int deltaX = (int)(targetX - currentPos.x);
    int deltaY = (int)(targetY - currentPos.y);

    // Mover mouse
    mouse_event(MOUSEEVENTF_MOVE, deltaX, deltaY, 0, 0);
}

// ============================================================
// MoveMouseSmooth - Move mouse suavemente
// ============================================================

void Aimbot::MoveMouseSmooth(float targetX, float targetY) {
    // Obter posição atual do mouse
    POINT currentPos;
    GetCursorPos(&currentPos);

    // Calcular movimento necessário
    float deltaX = targetX - currentPos.x;
    float deltaY = targetY - currentPos.y;

    // Adicionar ao histórico de movimento
    Vector4 currentMove(deltaX, deltaY, 0, 0);
    mouseHistory.Push(currentMove);

    // Obter média móvel para suavidade
    Vector4 smoothMove = mouseHistory.GetMovingAverage();

    // Aplicar suavidade (config.smoothness de 1-10)
    float smoothFactor = 1.0f / (config.smoothness * 0.5f);
    int moveX = (int)(smoothMove.X * smoothFactor);
    int moveY = (int)(smoothMove.Y * smoothFactor);

    // Mover mouse
    mouse_event(MOUSEEVENTF_MOVE, moveX, moveY, 0, 0);
}

// ============================================================
// SilentAim - Silent aim (não move o mouse visivelmente)
// ============================================================

void Aimbot::SilentAim(int targetIndex) {
    if (targetIndex < 0 || targetIndex >= ESP::GetPlayerCount()) return;

    PlayerData target = ESP::GetPlayer(targetIndex);

    // Calcular ângulos para silent aim
    Vector3 targetPos = target.position;
    Vector3 localPos = ESP::GetLocalPlayerPosition();

    // Vetor direção
    float dx = targetPos.X - localPos.X;
    float dy = targetPos.Y - localPos.Y;
    float dz = targetPos.Z - localPos.Z;

    // Calcular yaw (horizontal)
    float yaw = atan2(dy, dx) * 180.0f / 3.14159f;

    // Calcular pitch (vertical)
    float horizontalDist = sqrt(dx * dx + dy * dy);
    float pitch = -atan2(dz, horizontalDist) * 180.0f / 3.14159f;

    // TODO: Aplicar silent aim via WriteProcessMemory
    // Escrever yaw/pitch na memória do jogo

    std::cout << "[SilentAim] Yaw: " << yaw << " | Pitch: " << pitch << std::endl;
}

// ============================================================
// AimAtTarget - Mira no alvo (modo normal)
// ============================================================

void Aimbot::AimAtTarget(int targetIndex) {
    if (targetIndex < 0 || targetIndex >= ESP::GetPlayerCount()) return;

    PlayerData target = ESP::GetPlayer(targetIndex);

    // Usar posição futura para predição
    Vector3 aimPos = target.position;
    if (target.distance > 50.0f) {
        float futureTime = 0.1f; // 100ms
        aimPos = ESP::PredictTargetPosition(targetIndex, target.position, futureTime);
    }

    // Converter para coordenadas de tela
    float screenX, screenY;
    if (ESP::WorldToScreen((float*)&aimPos, &screenX, &screenY)) {
        if (config.smoothness > 1.0f) {
            MoveMouseSmooth(screenX, screenY);
        }
        else {
            MoveMouseInstant(screenX, screenY);
        }
    }
}

// ============================================================
// AimAtTargetSmooth - Mira suavemente no alvo
// ============================================================

void Aimbot::AimAtTargetSmooth(int targetIndex) {
    if (targetIndex < 0 || targetIndex >= ESP::GetPlayerCount()) return;

    PlayerData target = ESP::GetPlayer(targetIndex);

    // Usar posição futura para predição
    float futureTime = 0.1f * (config.smoothness / 5.0f);
    Vector3 futurePos = ESP::PredictTargetPosition(targetIndex, target.position, futureTime);

    // Converter para tela
    float screenX, screenY;
    if (ESP::WorldToScreen((float*)&futurePos, &screenX, &screenY)) {
        MoveMouseSmooth(screenX, screenY);
    }
}

// ============================================================
// Update - Atualiza aimbot a cada frame
// ============================================================

void Aimbot::Update() {
    if (!config.enabled) return;

    // Verificar tecla de ativação
    if (!(GetAsyncKeyState(config.aimKey) & 0x8000)) {
        return;
    }

    // Encontrar melhor alvo
    int targetIndex = FindBestTarget();

    if (targetIndex != -1) {
        if (config.silent) {
            SilentAim(targetIndex);
        }
        else if (config.smoothness > 1.0f) {
            AimAtTargetSmooth(targetIndex);
        }
        else {
            AimAtTarget(targetIndex);
        }
    }
}

// ============================================================
// Render - Desenha informações do aimbot
// ============================================================

void Aimbot::Render() {
    if (!config.enabled || !hasTarget) return;

    // Obter centro da tela
    int screenWidth = GetSystemMetrics(SM_CXSCREEN);
    int screenHeight = GetSystemMetrics(SM_CYSCREEN);
    float centerX = screenWidth / 2.0f;
    float centerY = screenHeight / 2.0f;

    // Desenhar FOV circle
    g_Renderer.DrawCircle(centerX, centerY, config.fov, { 255, 255, 255, 255 }, 1.0f);

    // Desenhar linha para o alvo
    if (currentTargetIndex != -1) {
        PlayerData target = ESP::GetPlayer(currentTargetIndex);
        g_Renderer.DrawLine(
            centerX, centerY,
            target.screenX, target.screenY,
            { 255, 0, 0, 255 },
            1.0f
        );

        // Desenhar distância
        char distText[32];
        snprintf(distText, sizeof(distText), "%.0fm", target.distance);
        // TODO: Implementar DrawText
    }
}

// ============================================================
// Shutdown - Limpeza
// ============================================================

void Aimbot::Shutdown() {
    hasTarget = false;
    currentTargetIndex = -1;
    mouseHistory.Clear();
    aimPointHistory.Clear();
}