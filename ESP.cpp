#include "ESP.h"
#include "Offsets.h"
#include "ScopeTransform.h"
#include "D3D11Renderer.h"
#include "GameFunctions.h"
#include "CircularBuffer.h"
#include "Prediction.h"
#include <iostream>
#include <cmath>
#include <algorithm>
#include <vector>

// Definição das variáveis estáticas
HANDLE ESP::hProcess = NULL;
uintptr_t ESP::moduleBase = 0;
std::vector<PlayerData> ESP::players;
bool ESP::initialized = false;
uintptr_t ESP::gameWorldPtr = 0;
uintptr_t ESP::localPlayerPtr = 0;
uint32_t ESP::localTeamId = 0;
float ESP::engineFPS = 0.0f;
Vector3 ESP::localPlayerPos = { 0, 0, 0 };
uintptr_t ESP::rendererPtr = 0;
uintptr_t ESP::screenInfoPtr = 0;
int ESP::screenWidth = 0;
int ESP::screenHeight = 0;
float ESP::fovScale = 1.0f;
SpotTypes ESP::g_SpotTypes = { 0 };

// Histórico de posições para smoothing (até 64 jogadores)
Vector4Buffer* ESP::g_PositionHistory = nullptr;
size_t ESP::g_MaxPlayers = 64;
int ESP::g_SmoothFrames = 5; // Número de frames para média móvel

// Dados internos para o hook
INTERNAL_DATA ESP::g_InternalData = { 0 };

bool ESP::ReadMemory(uintptr_t address, void* buffer, size_t size) {
    if (!hProcess || !address) return false;
    SIZE_T bytesRead = 0;
    return ReadProcessMemory(hProcess, (LPCVOID)address, buffer, size, &bytesRead) && bytesRead == size;
}

uintptr_t ESP::GetPointerAddress(uintptr_t ptr, std::vector<uint32_t> offsets) {
    uintptr_t addr = ptr;
    for (auto offset : offsets) {
        if (!ReadMemory(addr, &addr, sizeof(addr))) return 0;
        addr += offset;
    }
    return addr;
}

bool ESP::Initialize(HANDLE processHandle, uintptr_t base) {
    if (!processHandle || !base) return false;

    hProcess = processHandle;
    moduleBase = base;
    initialized = true;

    // Inicializar preditor de velocidade
    VelocityPredictor::Initialize(g_MaxPlayers);

    // Inicializar buffers de histórico
    g_PositionHistory = static_cast<Vector4Buffer*>(operator new[](sizeof(Vector4Buffer)* g_MaxPlayers));
    for (size_t i = 0; i < g_MaxPlayers; i++) {
        new (&g_PositionHistory[i]) Vector4Buffer(g_SmoothFrames);  // Placement new
    }

    // Obter informações da tela
    ReadMemory(moduleBase + Offsets::ScreenInfo, &screenInfoPtr, sizeof(screenInfoPtr));
    if (screenInfoPtr) {
        ReadMemory(screenInfoPtr + Offsets::ScreenInfo_ScreenWidth, &screenWidth, sizeof(screenWidth));
        ReadMemory(screenInfoPtr + Offsets::ScreenInfo_ScreenHeight, &screenHeight, sizeof(screenHeight));
        ReadMemory(screenInfoPtr + Offsets::ScreenInfo_FovScale, &fovScale, sizeof(fovScale));
    }

    // Inicializar spot types
    InitializeSpotTypes(&g_SpotTypes);

    std::cout << "[ESP] Inicializado. Base: 0x" << std::hex << base << std::dec << std::endl;
    std::cout << "[ESP] Screen: " << screenWidth << "x" << screenHeight << std::endl;
    std::cout << "[ESP] FOV Scale: " << fovScale << std::endl;
    std::cout << "[ESP] Smoothing: " << g_SmoothFrames << " frames" << std::endl;
    return true;
}

// ============================================================
// GetInternalData - Retorna dados internos (para hooks)
// ============================================================

INTERNAL_DATA* ESP::GetInternalData() {
    return &g_InternalData;
}

// ============================================================
// UpdateFrameData - Atualiza dados por frame (chamado pelo hook)
// ============================================================

void ESP::UpdateFrameData(float deltaTime) {
    g_InternalData.m_UpTime += deltaTime;
    g_InternalData.m_DeltaTime = deltaTime;
}

// ============================================================
// GetEngineFPS - Obtém FPS do motor Frostbite
// ============================================================

float ESP::GetEngineFPS() {
    if (!initialized) return 0.0f;

    uintptr_t gameRenderPtr = 0;
    if (!ReadMemory(moduleBase + Offsets::GameRender, &gameRenderPtr, sizeof(gameRenderPtr)) || !gameRenderPtr) {
        return 0.0f;
    }

    // TODO: Encontrar offset do FPS dentro do GameRender
    return 60.0f;
}

// ============================================================
// GetSoldierBonePosition - Obtém posição de um osso específico
// ============================================================

bool ESP::GetSoldierBonePosition(uintptr_t soldierEntity, uint32_t boneId, Vector3& outPos) {
    uintptr_t animatable = GetAnimatable(soldierEntity);
    if (!animatable) return false;

    Matrix4x4 boneTransform;
    GetBoneWorldTransform(animatable, boneId, &boneTransform, 1);

    if (!IsTransformMatrixIdentity(boneTransform)) {
        outPos.X = boneTransform.r[3].m128_f32[0];
        outPos.Y = boneTransform.r[3].m128_f32[1];
        outPos.Z = boneTransform.r[3].m128_f32[2];
        return true;
    }

    return false;
}

// ============================================================
// GetVehicleCenterPosition - Obtém centro do veículo via AABB
// ============================================================

Vector3 ESP::GetVehicleCenterPosition(uintptr_t vehicleEntity) {
    __m128 AABB[2];
    Matrix4x4 transform;

    ClientVehicleEntity__GetAABB(vehicleEntity, AABB, &transform);
    __m128 center = GetAABBCenter(transform, AABB[0], AABB[1]);

    return Vector3(center.m128_f32[0], center.m128_f32[1], center.m128_f32[2]);
}

// ============================================================
// IsEntityVisible - Verifica se entidade é visível (occlusion)
// ============================================================

bool ESP::IsEntityVisible(uintptr_t entity, bool isSoldier) {
    float screenRatio = (float)screenWidth / (float)screenHeight;

    if (isSoldier) {
        return !IsSoldierOccluded(entity, screenRatio, fovScale);
    }
    else {
        return !IsVehicleOccluded(entity, screenRatio, fovScale);
    }
}

// ============================================================
// SpotEntity - Marca/desmarca entidade no minimapa/mundo
// ============================================================

void ESP::SpotEntity(uintptr_t entity, int spotState) {
    ::SpotEntity(entity, &g_SpotTypes, spotState);
}

// ============================================================
// SmoothPosition - Aplica smoothing nas posições
// ============================================================

Vector2 ESP::SmoothPosition(int playerIndex, float rawX, float rawY, float distance, int teamId) {
    if (playerIndex < 0 || playerIndex >= (int)g_MaxPlayers) {
        return Vector2(rawX, rawY);
    }

    // Adicionar posição atual ao histórico
    Vector4 currentPos(rawX, rawY, distance, (float)teamId);
    g_PositionHistory[playerIndex].Push(currentPos);

    // Obter média móvel
    Vector4 smoothPos = g_PositionHistory[playerIndex].GetMovingAverage();

    return Vector2(smoothPos.X, smoothPos.Y);
}

// ============================================================
// PredictTargetPosition - Prevê posição futura do alvo
// ============================================================

Vector3 ESP::PredictTargetPosition(int playerIndex, const Vector3& currentPos, float futureTime) {
    if (!initialized || playerIndex < 0 || playerIndex >= (int)g_MaxPlayers)
        return currentPos;

    __m128 currentPos128 = _mm_set_ps(1.0f, currentPos.Z, currentPos.Y, currentPos.X);
    __m128 futurePos128 = VelocityPredictor::PredictFuturePosition(playerIndex, currentPos128, futureTime);

    return Vector3(
        futurePos128.m128_f32[0],
        futurePos128.m128_f32[1],
        futurePos128.m128_f32[2]
    );
}

// ============================================================
// UpdateVelocityPrediction - Atualiza previsão de velocidade
// ============================================================

void ESP::UpdateVelocityPrediction(int playerIndex, const Vector3& currentPos) {
    if (!initialized || playerIndex < 0 || playerIndex >= (int)g_MaxPlayers)
        return;

    __m128 currentPos128 = _mm_set_ps(1.0f, currentPos.Z, currentPos.Y, currentPos.X);
    VelocityPredictor::UpdatePrediction(playerIndex, currentPos128, g_InternalData.m_DeltaTime);
}

// ============================================================
// UpdateData - Atualiza dados dos jogadores
// ============================================================

void ESP::UpdateData() {
    if (!initialized) return;

    engineFPS = GetEngineFPS();

    // ============================================================
    // 1. Obter ponteiro do ClientGameWorld
    // ============================================================

    if (!ReadMemory(moduleBase + Offsets::ClientGameWorld, &gameWorldPtr, sizeof(gameWorldPtr)) || !gameWorldPtr) {
        return;
    }

    // ============================================================
    // 2. Obter ClientPlayerManager
    // ============================================================

    uintptr_t clientPlayerManager = 0;
    if (!ReadMemory(gameWorldPtr + 0x90, &clientPlayerManager, sizeof(clientPlayerManager)) || !clientPlayerManager) {
        return;
    }

    // ============================================================
    // 3. Obter jogador local
    // ============================================================

    localPlayerPtr = GetLocalClientPlayer(clientPlayerManager);
    if (!localPlayerPtr) return;

    // Ler time do jogador local
    ReadMemory(localPlayerPtr + Offsets::ClientPlayer_TeamId, &localTeamId, sizeof(localTeamId));

    // Obter soldier entity do jogador local
    uintptr_t localSoldierEntity = 0;
    ReadMemory(localPlayerPtr + Offsets::ClientPlayer_ClientSoldierEntity, &localSoldierEntity, sizeof(localSoldierEntity));

    if (localSoldierEntity) {
        ReadMemory(localSoldierEntity + Offsets::Position, &localPlayerPos, sizeof(localPlayerPos));
    }

    // ============================================================
    // 4. Obter array de jogadores
    // ============================================================

    uintptr_t playerArrayPtr = 0;
    int playerCount = 0;

    if (!ReadMemory(gameWorldPtr + 0x108, &playerArrayPtr, sizeof(playerArrayPtr)) || !playerArrayPtr) {
        return;
    }

    if (!ReadMemory(gameWorldPtr + 0x110, &playerCount, sizeof(playerCount)) || playerCount <= 0) {
        return;
    }

    if (playerCount > (int)g_MaxPlayers) playerCount = (int)g_MaxPlayers;

    // ============================================================
    // 5. Iterar sobre todos os jogadores
    // ============================================================

    players.clear();

    for (int i = 0; i < playerCount; i++) {
        uintptr_t playerAddress = 0;
        if (!ReadMemory(playerArrayPtr + (i * 8), &playerAddress, sizeof(playerAddress)) || !playerAddress) {
            continue;
        }

        // Pular jogador local
        if (playerAddress == localPlayerPtr) continue;

        // Verificar se está vivo
        if (!ClientPlayer__IsAlive(playerAddress)) continue;

        PlayerData p = {};
        p.address = playerAddress;
        p.index = i; // Guardar índice para smoothing

        // ============================================================
        // Obter SoldierEntity ou VehicleEntity
        // ============================================================

        uintptr_t controllableEntity = 0;
        ReadMemory(playerAddress + Offsets::ClientPlayer_ClientControllableEntity, &controllableEntity, sizeof(controllableEntity));

        uintptr_t soldierEntity = 0;
        ReadMemory(playerAddress + Offsets::ClientPlayer_ClientSoldierEntity, &soldierEntity, sizeof(soldierEntity));

        bool isSoldier = (soldierEntity && controllableEntity == soldierEntity && IsSoldier(soldierEntity));
        bool isVehicle = (!isSoldier && controllableEntity && IsVehicle(controllableEntity));

        if (!isSoldier && !isVehicle) continue;

        p.isSoldier = isSoldier;

        // ============================================================
        // Obter posição (bone para soldados, AABB center para veículos)
        // ============================================================

        if (isSoldier) {
            // Tentar obter posição da cabeça (bone 0)
            if (!GetSoldierBonePosition(soldierEntity, 0, p.position)) {
                // Fallback para posição do AABB
                __m128 AABB[2];
                Matrix4x4 transform;
                ClientSoldierEntity__GetAABB(soldierEntity, AABB, &transform);
                __m128 center = GetAABBCenter(transform, AABB[0], AABB[1]);
                p.position.X = center.m128_f32[0];
                p.position.Y = center.m128_f32[1];
                p.position.Z = center.m128_f32[2];
            }
        }
        else {
            // Veículo - usar centro do AABB
            Vector3 vehiclePos = GetVehicleCenterPosition(controllableEntity);
            p.position = vehiclePos;
        }

        // ============================================================
        // Ler time do jogador
        // ============================================================

        ReadMemory(playerAddress + Offsets::ClientPlayer_TeamId, &p.teamId, sizeof(p.teamId));

        // ============================================================
        // Ler saúde (via HealthComponent)
        // ============================================================

        if (isSoldier && soldierEntity) {
            uintptr_t healthComp = 0;
            if (ReadMemory(soldierEntity + Offsets::ClientSoldierEntity_BFClientSoldierHealthComponent, &healthComp, sizeof(healthComp)) && healthComp) {
                ReadMemory(healthComp + 0x30, &p.health, sizeof(p.health));
            }
        }

        if (p.health <= 0) p.health = 100.0f;
        p.maxHealth = 100.0f;

        // ============================================================
        // Calcular distância
        // ============================================================

        float dx = p.position.X - localPlayerPos.X;
        float dy = p.position.Y - localPlayerPos.Y;
        float dz = p.position.Z - localPlayerPos.Z;
        p.distance = sqrt(dx * dx + dy * dy + dz * dz);

        // ============================================================
        // Atualizar predição de velocidade
        // ============================================================

        UpdateVelocityPrediction(i, p.position);

        // ============================================================
        // Calcular posição futura (para ESP preditivo)
        // ============================================================

        float futureTime = 0.1f; // 100ms à frente
        p.futurePosition = PredictTargetPosition(i, p.position, futureTime);

        // ============================================================
        // Verificar visibilidade (occlusion)
        // ============================================================

        if (isSoldier) {
            p.isVisible = IsEntityVisible(soldierEntity, true);
        }
        else {
            p.isVisible = IsEntityVisible(controllableEntity, false);
        }

        // ============================================================
        // Converter para coordenadas de tela (posição atual)
        // ============================================================

        float worldPos[3] = { p.position.X, p.position.Y, p.position.Z };
        p.isOnScreen = WorldToScreen(worldPos, &p.rawScreenX, &p.rawScreenY);

        // ============================================================
        // Converter posição futura para tela (para trail)
        // ============================================================

        float futureWorldPos[3] = { p.futurePosition.X, p.futurePosition.Y, p.futurePosition.Z };
        WorldToScreen(futureWorldPos, &p.futureScreenX, &p.futureScreenY);

        if (p.isOnScreen) {
            // Aplicar smoothing nas posições
            Vector2 smoothPos = SmoothPosition(
                i,
                p.rawScreenX,
                p.rawScreenY,
                p.distance,
                p.teamId
            );
            p.screenX = smoothPos.X;
            p.screenY = smoothPos.Y;

            // Aplicar transformação da mira
            if (ScopeTransform::IsScopeActive()) {
                Vector2 transformed = ScopeTransform::TransformScreenPosition(
                    p.screenX, p.screenY,
                    (float)screenWidth,
                    (float)screenHeight
                );
                p.screenX = transformed.X;
                p.screenY = transformed.Y;
            }

            players.push_back(p);
        }
    }
}

// ============================================================
// WorldToScreen - Usa view matrix do Renderer
// ============================================================

bool ESP::WorldToScreen(float* worldPos, float* screenX, float* screenY) {
    if (!initialized) return false;

    uintptr_t rendererPtr = 0;
    if (!ReadMemory(moduleBase + Offsets::Renderer, &rendererPtr, sizeof(rendererPtr)) || !rendererPtr) {
        return false;
    }

    uintptr_t renderViewPtr = 0;
    if (!ReadMemory(rendererPtr + Offsets::Renderer_RenderView, &renderViewPtr, sizeof(renderViewPtr)) || !renderViewPtr) {
        return false;
    }

    float viewProjMatrix[16] = { 0 };
    if (!ReadMemory(renderViewPtr + Offsets::RenderView_ViewProjection, &viewProjMatrix, sizeof(viewProjMatrix))) {
        return false;
    }

    float x = worldPos[0];
    float y = worldPos[1];
    float z = worldPos[2];

    float w = viewProjMatrix[3] * x + viewProjMatrix[7] * y + viewProjMatrix[11] * z + viewProjMatrix[15];

    if (w < 0.01f) return false;

    float invW = 1.0f / w;
    float screenXf = (viewProjMatrix[0] * x + viewProjMatrix[4] * y + viewProjMatrix[8] * z + viewProjMatrix[12]) * invW;
    float screenYf = (viewProjMatrix[1] * x + viewProjMatrix[5] * y + viewProjMatrix[9] * z + viewProjMatrix[13]) * invW;

    *screenX = (screenXf + 1.0f) * 0.5f * screenWidth;
    *screenY = (1.0f - screenYf) * 0.5f * screenHeight;

    return true;
}

// ============================================================
// Render - Desenha ESP na tela
// ============================================================

void ESP::Render() {
    if (!initialized) return;

    // Desenhar círculo da mira
    if (ScopeTransform::IsScopeActive()) {
        ScopeTransform::DrawScopeCircle(
            (float)screenWidth,
            (float)screenHeight,
            { 255, 255, 255, 255 }
        );
    }

    for (const auto& p : players) {
        if (!p.isOnScreen) continue;

        // Cor baseada no time e visibilidade
        RGBA color;
        if (p.teamId == localTeamId) {
            color = p.isVisible ? RGBA{ 0, 255, 0, 255 } : RGBA{ 0, 100, 0, 255 }; // Verde
        }
        else {
            color = p.isVisible ? RGBA{ 255, 0, 0, 255 } : RGBA{ 100, 0, 0, 255 }; // Vermelho
        }

        // Tamanho da caixa baseado na distância
        float baseHeight = p.isSoldier ? 180.0f : 300.0f; // Veículos maiores
        float height = baseHeight * (100.0f / std::max(p.distance, 1.0f));
        float width = height * (p.isSoldier ? 0.5f : 0.8f);

        // Desenhar caixa principal
        g_Renderer.DrawBox(
            p.screenX - width / 2,
            p.screenY - height,
            width,
            height,
            color,
            p.isVisible ? 2.0f : 1.0f
        );

        // Desenhar trail de predição (linha da posição atual para futura)
        if (p.futureScreenX > 0 && p.futureScreenY > 0) {
            g_Renderer.DrawLine(
                p.screenX, p.screenY,
                p.futureScreenX, p.futureScreenY,
                { 255, 255, 0, 255 },
                1.0f
            );
        }

        // Barra de saúde
        float healthPercent = p.health / p.maxHealth;
        float healthWidth = width * healthPercent;

        // Fundo preto
        g_Renderer.DrawBox(
            p.screenX - width / 2,
            p.screenY - height - 10,
            width,
            5,
            { 0, 0, 0, 255 },
            1.0f
        );

        // Preenchimento verde
        g_Renderer.DrawBox(
            p.screenX - width / 2,
            p.screenY - height - 10,
            healthWidth,
            5,
            { 0, 255, 0, 255 },
            1.0f
        );

        // Ícone de visibilidade
        if (!p.isVisible) {
            // Desenhar linha diagonal indicando não visível
            g_Renderer.DrawLine(
                p.screenX - width / 2,
                p.screenY - height,
                p.screenX + width / 2,
                p.screenY,
                { 255, 255, 0, 255 },
                1.0f
            );
        }

        // Mostrar distância
        char distText[32];
        snprintf(distText, sizeof(distText), "%.0fm", p.distance);
        // TODO: Implementar DrawText no D3D11Renderer
    }

    // Debug
    static int frameCount = 0;
    frameCount++;
    if (frameCount % 100 == 0) {
        std::cout << "[ESP] Players: " << players.size()
            << " | Local Team: " << localTeamId
            << " | FPS: " << engineFPS << std::endl;
    }
}

// ============================================================
// SetSmoothFrames - Configura número de frames para smoothing
// ============================================================

void ESP::SetSmoothFrames(int frames) {
    if (frames < 1) frames = 1;
    if (frames > 30) frames = 30;

    g_SmoothFrames = frames;

    // Recriar buffers com novo tamanho
    g_PositionHistory.clear();
    g_PositionHistory.reserve(g_MaxPlayers);
    for (size_t i = 0; i < g_MaxPlayers; i++) {
        g_PositionHistory.emplace_back(g_SmoothFrames);  // Construtor com parâmetro
    }

    std::cout << "[ESP] Smoothing frames set to: " << frames << std::endl;
}

// ============================================================
// Shutdown - Limpeza
// ============================================================

void ESP::Shutdown() {
    initialized = false;
    players.clear();

    // Limpar predições
    VelocityPredictor::ClearPredictions();

    g_PositionHistory.clear();
    g_PositionHistory.shrink_to_fit();

    if (hProcess) {
        CloseHandle(hProcess);
        hProcess = NULL;
    }
}