#pragma once
#include <windows.h>
#include <cstdint>
#include <xmmintrin.h>
#include "MathTypes.h"
#include "Offsets.h"

// ============================================================
// Resource Manager Functions
// ============================================================

inline uint64_t ResourceManager_lookupDataContainer(uint16_t a1, const char* a2) {
    uint64_t* ResourceManagerEntries = (uint64_t*)(Offsets::ResourceManager_FirstEntry);
    if (!ResourceManagerEntries[a1]) return 0;

    uint64_t v1 = *(uint64_t*)(ResourceManagerEntries[a1] + Offsets::ResourceManager_LookupDataContainer_48);
    if (!v1) return 0;

    uint64_t Results[2] = { 0 };
    (*(void(__fastcall*)(uint64_t, uint64_t*, const char*))(Offsets::ResourceManager_LookupDataContainer))(v1, Results, a2);
    if (!Results[0]) return 0;

    uint64_t v2 = *(uint64_t*)(Results[0] + Offsets::ResourceManager_LookupDataContainer_20);
    if (!v2) return 0;

    return *(uint64_t*)(v2);
}

// ============================================================
// Server Connection Latency
// ============================================================

__forceinline unsigned int GetServerConnectionLatency() {
    uintptr_t clientGameContext = *(uintptr_t*)(Offsets::ClientGameContext);
    if (!clientGameContext) return 0;

    uintptr_t vtable = *(uintptr_t*)clientGameContext;
    if (!vtable) return 0;

    uintptr_t func = *(uintptr_t*)(vtable + Offsets::ClientGameContext__GetServerConnectionLatency);
    if (!func) return 0;

    return *(unsigned int*)((*(uintptr_t(__fastcall**)(uintptr_t))func)(clientGameContext));
}

// ============================================================
// Type Info Functions
// ============================================================

inline uint64_t get_typeinfo(uint64_t _Class) {
    return (*(uint64_t(__fastcall*)(void))(((uint64_t*)(*(uint64_t*)_Class))[0]))();
}

inline char IsSoldier(uint64_t _Class) {
    return get_typeinfo(_Class) == Offsets::ClientSoldierEntity__TypeInfo;
}

inline char IsVehicle(uint64_t _Class) {
    return get_typeinfo(_Class) == Offsets::ClientVehicleEntity__TypeInfo;
}

// ============================================================
// ClientPlayer Functions
// ============================================================

inline char ClientPlayer__IsAlive(uint64_t _ClientPlayer) {
    return (*(char(__fastcall*)(uint64_t))(*(uint64_t*)((*(uint64_t*)_ClientPlayer) + Offsets::ClientPlayer__IsAlive)))(_ClientPlayer);
}

inline uint64_t GetClientPlayerById(uint64_t _ClientPlayerManager, int _Id) {
    return (*(uint64_t(__fastcall*)(uint64_t, int))(Offsets::GetClientPlayerById))(_ClientPlayerManager, _Id);
}

inline uint64_t GetLocalClientPlayer(uint64_t _ClientPlayerManager) {
    return (*(uint64_t(__fastcall*)(uint64_t, uint64_t))(Offsets::GetLocalClientPlayer))(_ClientPlayerManager, 0);
}

inline uint64_t ClientPlayer__Entry(uint64_t _ClientPlayer) {
    return (*(uint64_t(__fastcall*)(uint64_t))(*(uint64_t*)((*(uint64_t*)_ClientPlayer) + Offsets::ClientPlayer__Entry)))(_ClientPlayer);
}

// ============================================================
// Entry Functions
// ============================================================

inline uint64_t Entry__EntryComponent(uint64_t _Entry) {
    return (*(uint64_t(__fastcall*)(uint64_t))(*(uint64_t*)((*(uint64_t*)_Entry) + Offsets::Entry__EntryComponent)))(_Entry);
}

// ============================================================
// Game Component Functions
// ============================================================

inline uint64_t GetGameComponent(uint64_t a1, uint64_t a2) {
    uint64_t pComponentCollection = *(uint64_t*)(a1 + Offsets::GameEntity_ComponentCollection);
    if (!pComponentCollection) return 0;

    uint64_t pComponentCollectionEntry = pComponentCollection + 0x10;
    uint64_t pComponentCollectionEnd = pComponentCollection + 0x10 + 0x20LL * *(uint8_t*)(pComponentCollection + 8);

    if (pComponentCollection + 0x10 == pComponentCollectionEnd) return 0;

    while ((uint16_t)(*(uint16_t*)(pComponentCollectionEntry)-*(uint16_t*)(a2 + Offsets::ClassId)) >
        (uint16_t)(*(uint16_t*)(a2 + Offsets::LastSubClassId) - *(uint16_t*)(a2 + Offsets::ClassId)) ||
        *(uint64_t*)(pComponentCollectionEntry + 0x10) == 0) {
        pComponentCollectionEntry += 0x20;
        if (pComponentCollectionEntry == pComponentCollectionEnd) return 0;
    }

    return *(uint64_t*)(pComponentCollectionEntry + 0x10);
}

inline uint64_t GetClientSpottingTargetComponent(uint64_t _BaseClass) {
    return GetGameComponent(_BaseClass, Offsets::ClientSpottingTargetComponent__TypeInfo);
}

// ============================================================
// AABB & Transform Functions
// ============================================================

inline void ClientSoldierEntity__GetAABB(uint64_t _ClientSoldierEntity, __m128* _AABB, Matrix4x4* _TransformOptional) {
    __m128 Result[8] = { 0 };
    (*(void(__fastcall*)(uint64_t, __m128*))(*(uint64_t*)((*(uint64_t*)_ClientSoldierEntity) + Offsets::ClientSoldierEntity__GetAABB)))(_ClientSoldierEntity, Result);
    _AABB[0] = Result[4];
    _AABB[1] = Result[5];
    if (_TransformOptional) {
        _TransformOptional->r[0] = Result[0];
        _TransformOptional->r[1] = Result[1];
        _TransformOptional->r[2] = Result[2];
        _TransformOptional->r[3] = Result[3];
    }
}

inline void ClientVehicleEntity__GetAABB(uint64_t _ClientVehicleEntity, __m128* _AABB, Matrix4x4* _TransformOptional) {
    __m128 Result[8] = { 0 };
    (*(void(__fastcall*)(uint64_t, __m128*))(*(uint64_t*)((*(uint64_t*)_ClientVehicleEntity) + Offsets::ClientVehicleEntity__GetAABB)))(_ClientVehicleEntity, Result);
    _AABB[0] = Result[4];
    _AABB[1] = Result[5];
    if (_TransformOptional) {
        _TransformOptional->r[0] = Result[0];
        _TransformOptional->r[1] = Result[1];
        _TransformOptional->r[2] = Result[2];
        _TransformOptional->r[3] = Result[3];
    }
}

inline void ClientSoldierEntity__GetTransform(uint64_t _ClientSoldierEntity, Matrix4x4* _Transform) {
    (*(void(__fastcall*)(uint64_t, Matrix4x4*))(*(uint64_t*)((*(uint64_t*)_ClientSoldierEntity) + Offsets::ClientSoldierEntity__GetTransform)))(_ClientSoldierEntity, _Transform);
}

inline void ClientVehicleEntity__GetTransform(uint64_t _ClientVehicleEntity, Matrix4x4* _Transform) {
    (*(void(__fastcall*)(uint64_t, Matrix4x4*))(*(uint64_t*)((*(uint64_t*)_ClientVehicleEntity) + Offsets::ClientVehicleEntity__GetTransform)))(_ClientVehicleEntity, _Transform);
}

inline BOOL ClientGameEntity__GetTransform(uint64_t _ClientGameEntity, Matrix4x4* _Transform) {
    if (IsSoldier(_ClientGameEntity)) {
        ClientSoldierEntity__GetTransform(_ClientGameEntity, _Transform);
        return TRUE;
    }
    if (IsVehicle(_ClientGameEntity)) {
        ClientVehicleEntity__GetTransform(_ClientGameEntity, _Transform);
        return TRUE;
    }
    return FALSE;
}

// ============================================================
// Bone Functions
// ============================================================

inline uint64_t GetAnimatable(uint64_t _ClientSoldierEntity) {
    uint64_t vftable_270 = *(uint64_t*)(_ClientSoldierEntity + Offsets::ClientSoldierEntity_270);
    if (!vftable_270) return 0;

    uint64_t GetClientSubStepAntAnimatableEntity = *(uint64_t*)(vftable_270 + Offsets::ClientSoldierEntity_270__GetClientSubStepAntAnimatableEntity);
    if (!GetClientSubStepAntAnimatableEntity) return 0;

    uint64_t pClientSubStepAntAnimatableEntity = (*(uint64_t(__fastcall*)(uint64_t))(GetClientSubStepAntAnimatableEntity))(_ClientSoldierEntity + Offsets::ClientSoldierEntity_270);
    if (!pClientSubStepAntAnimatableEntity) return 0;

    return *(uint64_t*)(pClientSubStepAntAnimatableEntity + Offsets::ClientSubStepAntAnimatableEntity_Animatable);
}

inline void GetBoneWorldTransform(uint64_t _Animatable, uint32_t _BoneId, Matrix4x4* _Transform, char a4) {
    (*(void(__fastcall*)(uint64_t, uint32_t, Matrix4x4*, char))(Offsets::Animatable_GetBoneWorldTransform))(_Animatable, _BoneId, _Transform, a4);
}

// ============================================================
// Weapon Functions
// ============================================================

inline uint64_t ClientSoldierWeaponsComponent__GetActiveWeapon(uint64_t _ClientSoldierWeaponsComponent) {
    return (*(uint64_t(__fastcall*)(uint64_t))(Offsets::ClientSoldierWeaponsComponent__GetActiveWeapon))(_ClientSoldierWeaponsComponent);
}

inline uint64_t GetClientSoldierWeapon(uint64_t _ClientSoldierEntity) {
    uint64_t pClientSoldierWeaponsComponent = *(uint64_t*)(_ClientSoldierEntity + Offsets::ClientSoldierEntity_ClientSoldierWeaponsComponent);
    if (!pClientSoldierWeaponsComponent) return 0;
    return ClientSoldierWeaponsComponent__GetActiveWeapon(pClientSoldierWeaponsComponent);
}

// ============================================================
// Input Functions
// ============================================================

inline uint64_t GetBorderInputNode() {
    uint32_t BorderInputNodeIndex = *(uint32_t*)(Offsets::BorderInputNodeIndex);
    return (*(uint64_t(__fastcall*)(uint32_t))(Offsets::GetBorderInputNode))(BorderInputNodeIndex);
}

inline char InputManKeyboard__IsDown(uint64_t _InputManKeyboard, uint32_t _InputDeviceKey) {
    return (*(char(__fastcall*)(uint64_t, uint32_t, uint64_t))(*(uint64_t*)((*(uint64_t*)_InputManKeyboard) + Offsets::InputManKeyboard__IsDown)))(_InputManKeyboard, _InputDeviceKey, 0);
}

// ============================================================
// Occlusion Functions
// ============================================================

inline BOOL IsOccluded(uint64_t _OcclusionBaseComponent, float _ScreenRatio, float _FovScale) {
    volatile int i32_25_0 = 0x41c80000;
    volatile float f32_25_0 = *(volatile float*)&i32_25_0;
    volatile int i32_190_0 = 0x433e0000;
    volatile float f32_190_0 = *(volatile float*)&i32_190_0;

    float OcclusionValue1 = *(float*)(_OcclusionBaseComponent + Offsets::OcclusionBaseComponent_OcclusionValue1);
    float OcclusionValue2 = *(float*)(_OcclusionBaseComponent + Offsets::OcclusionBaseComponent_OcclusionValue2);

    float VisibilityValue = (sqrtf(_ScreenRatio * OcclusionValue1) * OcclusionValue2 * _FovScale) * f32_190_0;
    return (VisibilityValue < f32_25_0) ? TRUE : FALSE;
}

inline BOOL IsSoldierOccluded(uint64_t _ClientSoldierEntity, float _ScreenRatio, float _FovScale) {
    uint64_t pSoldierPhysicsOcclusionComponent = *(uint64_t*)(_ClientSoldierEntity + Offsets::ClientSoldierEntity_SoldierPhysicsOcclusionComponent);
    if (!pSoldierPhysicsOcclusionComponent) return FALSE;
    return IsOccluded(pSoldierPhysicsOcclusionComponent, _ScreenRatio, _FovScale);
}

inline BOOL IsVehicleOccluded(uint64_t _ClientVehicleEntity, float _ScreenRatio, float _FovScale) {
    uint64_t pVehicleOcclusionComponent = *(uint64_t*)(_ClientVehicleEntity + Offsets::ClientVehicleEntity_VehicleOcclusionComponent);
    if (!pVehicleOcclusionComponent) return FALSE;
    return IsOccluded(pVehicleOcclusionComponent, _ScreenRatio, _FovScale);
}

// ============================================================
// SetAuthorativeAiming - Função para controle de mira
// ============================================================

inline void SetAuthorativeAiming(__int64 a1, float a2, float a3, char a4) {
    *(unsigned int*)(a1 + 0xB70) |= 0x1E0000u;
    *(float*)(a1 + 0xBF4) = a2;
    *(float*)(a1 + 0xBB0) = a3;
    *(unsigned int*)(a1 + 0xBDC) = 0;
    *(unsigned int*)(a1 + 0xB5C) = 0;

    unsigned int ServerConnectionLatency = GetServerConnectionLatency();

    if (a4) {
        *(unsigned int*)(a1 + 0xB70) |= 1u;
        *(unsigned int*)(a1 + 0xB98) = ServerConnectionLatency;
    }

    *(unsigned int*)(a1 + 0xB8C) |= 0x80000000;
    *(float*)(a1 + 0x1718) = a2;
    *(float*)(a1 + 0x1720) = a3;
    *(unsigned int*)(a1 + 0xBD8) = ServerConnectionLatency;
    *(char*)(a1 + 0x181) = 1;
}

// ============================================================
// ClientSoldierPlayerEntryComponent Aiming
// ============================================================

inline void ClientSoldierPlayerEntryComponent__SetAuthorativeAiming(__int64 _ClientSoldierPlayerEntryComponent,
    float _Yaw, float _Pitch, char a4) {
    volatile int pi_i32 = 0x40490fdb;
    volatile float pi_f32 = *(volatile float*)&pi_i32;
    volatile int _pi_i32 = 0xc0490fdb;
    volatile float _pi_f32 = *(volatile float*)&_pi_i32;
    volatile int pi_2_i32 = 0x40c90fdb;
    volatile float pi_2_f32 = *(volatile float*)&pi_2_i32;

    float Pitch = fminf(fmaxf(_Pitch, _pi_f32), pi_f32);
    float Yaw = fminf(fmaxf(_Yaw, 0.0f), pi_2_f32);

    uint64_t pClientAimEntity = *(uint64_t*)(_ClientSoldierPlayerEntryComponent +
        Offsets::ClientSoldierPlayerEntryComponent_ClientAimEntity);
    if (pClientAimEntity) {
        SetAuthorativeAiming(pClientAimEntity, Yaw, Pitch, a4);
    }

    __m128 AnglesToWrite = { 0 };
    AnglesToWrite.m128_f32[0] = Yaw;
    AnglesToWrite.m128_f32[1] = Pitch;
    *(__m128*)(_ClientSoldierPlayerEntryComponent +
        Offsets::ClientSoldierPlayerEntryComponent_ViewAngles) = AnglesToWrite;
}

// ============================================================
// Spotting Functions
// ============================================================

struct SpotTypes {
    uint64_t IsSpottedMinimap;
    uint64_t IsSpottedWorld;
    uint64_t IsSpottedWorld_NoOcclusion;
    uint64_t IsSpottedKillerReviver;
};

inline char InitializeSpotTypes(SpotTypes* _SpotTypes) {
    uint64_t pCommonPublicChannels = ResourceManager_lookupDataContainer(0, "Common/Gameplay/CommonPublicChannels");
    if (!pCommonPublicChannels) return 0;

    uint64_t pArray = *(uint64_t*)(pCommonPublicChannels + Offsets::CommonPublicChannels_Array);
    if (!pArray) return 0;

    uint32_t ArraySize = *(uint32_t*)(pArray - 4);
    if (!ArraySize || ArraySize > MAXUINT16) return 0;

    uint64_t spottedMinimap = 0;
    uint64_t spottedWorld = 0;
    uint64_t spottedWorld_NoOcclusion = 0;
    uint64_t spottedKillerReviver = 0;

    for (uint64_t i = 0; i < (uint64_t)ArraySize; i++) {
        uint64_t pDataContainer = *(uint64_t*)(pArray + (i * 8));
        if (!pDataContainer) continue;

        uint64_t pName = *(uint64_t*)(pDataContainer + Offsets::DataContainer_Name);
        if (!pName) continue;

        uint32_t Hash = fnv1a_32_hash((const char*)pName);
        // Você precisará adicionar os hashes reais aqui
    }

    if (!spottedMinimap || !spottedWorld || !spottedWorld_NoOcclusion || !spottedKillerReviver) return 0;

    _SpotTypes->IsSpottedMinimap = spottedMinimap;
    _SpotTypes->IsSpottedWorld = spottedWorld;
    _SpotTypes->IsSpottedWorld_NoOcclusion = spottedWorld_NoOcclusion;
    _SpotTypes->IsSpottedKillerReviver = spottedKillerReviver;

    return 1;
}

inline char SetSpotType(uint64_t _ClientSpottingTargetComponent_158, uint64_t _Entry, char _SpotType) {
    return (*(char(__fastcall*)(uint64_t, uint64_t, char))(Offsets::SetSpotType))(_ClientSpottingTargetComponent_158, _Entry, _SpotType);
}

inline void SpotEntity(uint64_t _ClientGameEntity, SpotTypes* _SpotTypes, int _State) {
    uint64_t pClientSpottingTargetComponent = GetGameComponent(_ClientGameEntity, Offsets::ClientSpottingTargetComponent__TypeInfo);
    if (!pClientSpottingTargetComponent) return;

    uint64_t pClientSpottingTargetComponentData = *(uint64_t*)(pClientSpottingTargetComponent + Offsets::GameComponent_GameComponentData);
    if (!pClientSpottingTargetComponentData) return;

    uint64_t NumSpotTypes = 0;
    uint64_t pSpotTypes[32] = { 0 };

    uint64_t pArray_88 = *(uint64_t*)(pClientSpottingTargetComponentData + Offsets::ClientSpottingTargetComponentData_88);
    if (pArray_88) {
        uint32_t ArraySize_88 = *(uint32_t*)(pArray_88 - 4);
        for (uint64_t i = 0; i < (uint64_t)ArraySize_88; i++) {
            uint64_t pSpotType = *(uint64_t*)(pArray_88 + (i * 16) + 8);
            BOOL duplicate = FALSE;
            for (uint64_t c = 0; c < NumSpotTypes; c++) {
                if (pSpotType == pSpotTypes[c]) {
                    duplicate = TRUE;
                    break;
                }
            }
            if (!duplicate && pSpotType && NumSpotTypes < 32) {
                pSpotTypes[NumSpotTypes++] = pSpotType;
            }
        }
    }

    uint64_t pArray_70 = *(uint64_t*)(pClientSpottingTargetComponentData + Offsets::ClientSpottingTargetComponentData_70);
    if (pArray_70) {
        uint32_t ArraySize_70 = *(uint32_t*)(pArray_70 - 4);
        for (uint64_t i = 0; i < (uint64_t)ArraySize_70; i++) {
            uint64_t pSpotType = *(uint64_t*)(pArray_70 + (i * 16) + 8);
            BOOL duplicate = FALSE;
            for (uint64_t c = 0; c < NumSpotTypes; c++) {
                if (pSpotType == pSpotTypes[c]) {
                    duplicate = TRUE;
                    break;
                }
            }
            if (!duplicate && pSpotType && NumSpotTypes < 32) {
                pSpotTypes[NumSpotTypes++] = pSpotType;
            }
        }
    }

    if (_State == 1) {
        for (uint64_t i = 0; i < NumSpotTypes; i++) {
            if (pSpotTypes[i] == _SpotTypes->IsSpottedMinimap ||
                pSpotTypes[i] == _SpotTypes->IsSpottedWorld ||
                pSpotTypes[i] == _SpotTypes->IsSpottedWorld_NoOcclusion ||
                pSpotTypes[i] == _SpotTypes->IsSpottedKillerReviver) {
                SetSpotType(pClientSpottingTargetComponent + Offsets::ClientSpottingTargetComponent_140, pSpotTypes[i], 1);
            }
        }
    }
    else {
        for (uint64_t i = 0; i < NumSpotTypes; i++) {
            SetSpotType(pClientSpottingTargetComponent + Offsets::ClientSpottingTargetComponent_140, pSpotTypes[i], 0);
        }
    }
}

// ============================================================
// Network & Suicide Functions
// ============================================================

inline void ClientConnection__SendMessage(uint64_t _ClientConnection, void* _Message) {
    (*(void(__fastcall*)(uint64_t, void*))(*(uint64_t*)((*(uint64_t*)_ClientConnection) + Offsets::ClientConnection__SendMessage)))(_ClientConnection, _Message);
}

inline void NetworkSuicideMessage__NetworkSuicideMessage(void* _NetworkSuicideMessage) {
    (*(void(__fastcall*)(void*, int))(Offsets::NetworkSuicideMessage__NetworkSuicideMessage))(_NetworkSuicideMessage, 0);
}

inline void Redeploy() {
    uint64_t pClientGameContext = *(uint64_t*)(Offsets::ClientGameContext);
    if (!pClientGameContext) return;

    uint64_t pOnlineManager = *(uint64_t*)(pClientGameContext + Offsets::ClientGameContext_OnlineManager);
    if (!pOnlineManager) return;

    uint64_t pClientConnection = *(uint64_t*)(pOnlineManager + Offsets::OnlineManager_ClientConnection);
    if (!pClientConnection) return;

    uint64_t pClientPlayerManager = *(uint64_t*)(pClientGameContext + Offsets::ClientGameContext_ClientPlayerManager);
    if (!pClientPlayerManager) return;

    uint64_t pClientPlayer = GetLocalClientPlayer(pClientPlayerManager);
    if (!pClientPlayer) return;

    if (!ClientPlayer__IsAlive(pClientPlayer)) return;

    char Msg[0x100] = { 0 };
    NetworkSuicideMessage__NetworkSuicideMessage(Msg);
    ClientConnection__SendMessage(pClientConnection, Msg);
}

// ============================================================
// Projectile Functions
// ============================================================

inline uint64_t GetProjectileData(uint64_t _BFClientWeapon) {
    return (*(uint64_t(__fastcall*)(uint64_t, uint64_t, uint8_t))(Offsets::GetProjectileData))(_BFClientWeapon, 0, 0);
}

inline void GetProjectileInitialSpeed(uint64_t _BFClientWeapon, __m128* _InitialSpeed) {
    __m128 InitialSpeed = { 0 };
    (*(uint64_t(__fastcall*)(uint64_t, __m128*))(Offsets::GetProjectileInitialSpeed))(_BFClientWeapon, &InitialSpeed);
    *_InitialSpeed = InitialSpeed;
}

// ============================================================
// ClientPlayer Entry Helpers
// ============================================================

inline BOOL ClientPlayer__IsShowingSoldier(uint64_t _ClientPlayer) {
    uint64_t pEntry = ClientPlayer__Entry(_ClientPlayer);
    if (!pEntry) return FALSE;

    uint64_t pClientPlayerEntryComponent = Entry__EntryComponent(pEntry);
    if (!pClientPlayerEntryComponent) return FALSE;

    uint64_t pClientPlayerEntryComponentData = *(uint64_t*)(pClientPlayerEntryComponent + Offsets::GameComponent_GameComponentData);
    if (!pClientPlayerEntryComponentData) return FALSE;

    if (!*(char*)(pClientPlayerEntryComponentData + Offsets::ClientPlayerEntryComponentData_ShowSoldierInEntry))
        return FALSE;

    if (*(char*)(pClientPlayerEntryComponentData + Offsets::ClientPlayerEntryComponentData_IsShielded))
        return FALSE;

    return TRUE;
}

// ============================================================
// Weapon Helpers
// ============================================================

inline uint64_t GetLocalPlayerClientWeapon() {
    uint64_t pClientGameContext = *(uint64_t*)(Offsets::ClientGameContext);
    if (!pClientGameContext) return 0;

    uint64_t pClientPlayerManager = *(uint64_t*)(pClientGameContext + Offsets::ClientGameContext_ClientPlayerManager);
    if (!pClientPlayerManager) return 0;

    uint64_t pClientPlayer = GetLocalClientPlayer(pClientPlayerManager);
    if (!pClientPlayer) return 0;

    if (!ClientPlayer__IsAlive(pClientPlayer)) return 0;

    uint64_t pClientSoldierEntity = *(uint64_t*)(pClientPlayer + Offsets::ClientPlayer_ClientSoldierEntity);
    if (!pClientSoldierEntity || !IsSoldier(pClientSoldierEntity)) return 0;

    uint64_t pClientControllableEntity = *(uint64_t*)(pClientPlayer + Offsets::ClientPlayer_ClientControllableEntity);
    if (pClientControllableEntity != pClientSoldierEntity) return 0;

    uint64_t pClientAttachableEntity = *(uint64_t*)(pClientPlayer + Offsets::ClientPlayer_ClientAttachableEntity);
    if (pClientAttachableEntity) return 0;

    uint64_t pClientSoldierWeapon = GetClientSoldierWeapon(pClientSoldierEntity);
    if (!pClientSoldierWeapon) return 0;

    uint64_t pBFClientWeapon = *(uint64_t*)(pClientSoldierWeapon + Offsets::ClientSoldierWeapon_BFClientWeapon);
    return pBFClientWeapon;
}

// ============================================================
// Breath Sway
// ============================================================

inline float GetBreathSway(uint64_t _ClientSoldierWeaponsComponent) {
    return *(float*)(_ClientSoldierWeaponsComponent + Offsets::ClientSoldierWeaponsComponent_BreathSway);
}