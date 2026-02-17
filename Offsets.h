#pragma once
#include <cstdint>
#include <windows.h>

namespace Offsets {
    // ============================================================
    // Game Context & Core (ATUALIZADO)
    // ============================================================
    inline constexpr uintptr_t ClientGameContext = 0x149A3FD98;           // [+] NOVO
    inline constexpr uintptr_t GetLocalClientPlayer = 0x1436ED1D0;        // [+] NOVO
    inline constexpr uintptr_t GetClientPlayerById = 0x1436ED470;         // [+] NOVO
    inline constexpr uintptr_t Renderer = 0x149AD4718;                    // [+] NOVO
    inline constexpr uintptr_t ScreenInfo = 0x149A2AE00;                  // [+] NOVO
    inline constexpr uintptr_t ResourceManager_LookupDataContainer = 0x144999C70; // [+] NOVO
    inline constexpr uintptr_t ResourceManager_FirstEntry = 0x14A149DB0;  // [+] NOVO
    inline constexpr uintptr_t IngameConsole = 0x149A49988;                // [+] NOVO
    inline constexpr uintptr_t IngameConsole__vftable = 0x1487A7480;      // [+] NOVO
    inline constexpr uintptr_t BorderInputNodeIndex = 0x14A10B520;        // [+] NOVO
    inline constexpr uintptr_t GetBorderInputNode = 0x143A16600;          // [+] NOVO
    inline constexpr uintptr_t Animatable_GetBoneWorldTransform = 0x1409B4F50; // [+] NOVO
    inline constexpr uintptr_t NetworkSuicideMessage__NetworkSuicideMessage = 0x1475C3D50; // [+] NOVO
    inline constexpr uintptr_t SetSpotType = 0x143D4B1E0;                 // [+] NOVO
    inline constexpr uintptr_t ClientSoldierWeaponsComponent__GetActiveWeapon = 0x1451A8E60; // [+] NOVO
    inline constexpr uintptr_t GetProjectileInitialSpeed = 0x141092860;   // [+] NOVO
    inline constexpr uintptr_t GetProjectileData = 0x1410BCE10;           // [+] NOVO

    // ============================================================
    // ClientGameContext Offsets
    // ============================================================
    inline constexpr uintptr_t ClientGameContext_ClientPlayerManager = 0x90;        // [+]
    inline constexpr uintptr_t ClientGameContext_OnlineManager = 0x98;              // [+]
    inline constexpr uintptr_t ClientGameContext__GetServerConnectionLatency = (2 * 0x8); // [+] | Virtual Function offset 0x10

    // ============================================================
    // ClientPlayer Offsets
    // ============================================================
    inline constexpr uintptr_t ClientPlayer_PlayerName = 0x28;            // [+]
    inline constexpr uintptr_t ClientPlayer_TeamId = 0x68;                // [+]
    inline constexpr uintptr_t ClientPlayer_ClientControllableEntity = 0xC0; // [+]
    inline constexpr uintptr_t ClientPlayer_ClientAttachableEntity = 0xD0; // [+]
    inline constexpr uintptr_t ClientPlayer_ClientSoldierEntity = 0xE0;   // [+]
    inline constexpr uintptr_t ClientPlayer__IsAlive = (9 * 0x8);         // [+] | Virtual Function offset 0x48
    inline constexpr uintptr_t ClientPlayer__Entry = (2 * 0x8);           // [+] | Virtual Function offset 0x10

    // ============================================================
    // Entry & Component Offsets
    // ============================================================
    inline constexpr uintptr_t Entry__EntryComponent = (1 * 0x8);         // [+] | Virtual Function offset 0x8
    inline constexpr uintptr_t GameComponent_GameComponentData = 0x8;     // [+] | This will never change
    inline constexpr uintptr_t GameEntity_ComponentCollection = 0x68;     // [+] | Is used by GetTransform
    inline constexpr uintptr_t ClassId = 0x38;                            // [+] | This will never change
    inline constexpr uintptr_t LastSubClassId = 0x3A;                     // [+] | This will never change

    // ============================================================
    // Online & Connection
    // ============================================================
    inline constexpr uintptr_t OnlineManager_ClientConnection = 0x50;     // [+]
    inline constexpr uintptr_t ClientConnection__SendMessage = (22 * 0x8); // [+] | Virtual Function offset 0xB0

    // ============================================================
    // TypeInfo Pointers (ATUALIZADO)
    // ============================================================
    inline constexpr uintptr_t ClientSoldierEntity__TypeInfo = 0x149CB8D60;      // [+] NOVO
    inline constexpr uintptr_t ClientVehicleEntity__TypeInfo = 0x149B204F0;      // [+] NOVO
    inline constexpr uintptr_t ClientSpottingTargetComponent__TypeInfo = 0x1494A6D80; // [+] NOVO
    inline constexpr uintptr_t ClientDiceShooterVehicleEntryComponent__TypeInfo = 0x14970CD70; // [+] NOVO

    // ============================================================
    // Soldier Entity Offsets
    // ============================================================
    inline constexpr uintptr_t ClientSoldierEntity_BFClientSoldierHealthComponent = 0x100; // [+]
    inline constexpr uintptr_t ClientSoldierEntity_ClientSoldierWeaponsComponent = 0x1700; // [+] NOVO (era 0x16E8)
    inline constexpr uintptr_t ClientSoldierEntity_SoldierPhysicsOcclusionComponent = 0x1558; // [+] NOVO (era 0x1548)
    inline constexpr uintptr_t ClientSoldierEntity_270 = 0x270;               // [+]
    inline constexpr uintptr_t ClientSoldierEntity__GetAABB = (26 * 0x8);     // [+] | Virtual Function offset 0xD0
    inline constexpr uintptr_t ClientSoldierEntity__GetTransform = (27 * 0x8); // [+] | Virtual Function offset 0xD8
    inline constexpr uintptr_t ClientSoldierEntity_270__GetClientSubStepAntAnimatableEntity = (2 * 0x8); // [+] | Virtual Function offset 0x10

    // ============================================================
    // Vehicle Entity Offsets
    // ============================================================
    inline constexpr uintptr_t ClientVehicleEntity_VehicleOcclusionComponent = 0x1048; // [+] NOVO (era 0x1038)
    inline constexpr uintptr_t ClientVehicleEntity__GetAABB = (26 * 0x8);     // [+] | Virtual Function offset 0xD0
    inline constexpr uintptr_t ClientVehicleEntity__GetTransform = (27 * 0x8); // [+] | Virtual Function offset 0xD8

    // ============================================================
    // Occlusion Component
    // ============================================================
    inline constexpr uintptr_t OcclusionBaseComponent_OcclusionValue1 = 0x40; // [+]
    inline constexpr uintptr_t OcclusionBaseComponent_OcclusionValue2 = 0x48; // [+]

    // ============================================================
    // Client Player Entry Component
    // ============================================================
    inline constexpr uintptr_t ClientPlayerEntryComponentData_IsShielded = 0x12B; // [+] NOVO
    inline constexpr uintptr_t ClientPlayerEntryComponentData_ShowSoldierInEntry = 0x12C; // [+] NOVO

    // ============================================================
    // Weapons & Projectiles
    // ============================================================
    inline constexpr uintptr_t ClientSoldierWeaponsComponent_BreathSway = 0x98; // [+] NOVO
    inline constexpr uintptr_t ClientSoldierWeapon_BFClientWeapon = 0x94D8;     // [+] NOVO (era 0x94B8)
    inline constexpr uintptr_t BFClientWeapon_Shootspace = 0x1C0;               // [+]

    // Projectile Data
    inline constexpr uintptr_t ProjectileData_Bullet_Gravity = 0x1E4;           // [+]
    inline constexpr uintptr_t ProjectileData_Bullet_Drag = 0x1E8;              // [+]
    inline constexpr uintptr_t ProjectileData_GL_Gravity = 0x1D0;               // [+]
    inline constexpr uintptr_t ProjectileData_GL_Drag = 0x1D4;                  // [+]

    // ============================================================
    // Renderer & Screen
    // ============================================================
    inline constexpr uintptr_t Renderer_RenderView = 0x60;                      // [+]
    inline constexpr uintptr_t RenderView_Transform = 0x40;                     // [+]
    inline constexpr uintptr_t RenderView_ViewMatrix = 0x2C0;                   // [+]
    inline constexpr uintptr_t RenderView_ViewMatrixInverse = 0x340;            // [+]
    inline constexpr uintptr_t RenderView_ProjectionMatrix = 0x380;             // [+]
    inline constexpr uintptr_t RenderView_ViewProjection = 0x480;               // [+]

    inline constexpr uintptr_t ScreenInfo_ScreenWidth = 0x1F8;                  // [+]
    inline constexpr uintptr_t ScreenInfo_ScreenHeight = 0x1FC;                 // [+]
    inline constexpr uintptr_t ScreenInfo_FovScale = 0x200;                     // [+]

    // ============================================================
    // Input & Console
    // ============================================================
    inline constexpr uintptr_t IngameConsole__PreFrame = (4 * 0x8);             // [+] | Virtual Function offset 0x20
    inline constexpr uintptr_t BorderInputNode_InputManKeyboard = 0x78;         // [+]
    inline constexpr uintptr_t InputManKeyboard__IsDown = (9 * 0x8);            // [+] | Virtual Function offset 0x48

    // ============================================================
    // Animation & Bones
    // ============================================================
    inline constexpr uintptr_t ClientSubStepAntAnimatableEntity_Animatable = 0x40; // [+]

    // ============================================================
    // Aim & View
    // ============================================================
    inline constexpr uintptr_t ClientSoldierPlayerEntryComponent_ClientAimEntity = 0xAC8; // [+]
    inline constexpr uintptr_t ClientSoldierPlayerEntryComponent_ViewAngles = 0xC00; // [+]

    // ============================================================
    // Spotting Target Component
    // ============================================================
    inline constexpr uintptr_t ClientSpottingTargetComponent_140 = 0x140;       // [+]
    inline constexpr uintptr_t ClientSpottingTargetComponentData_70 = 0x70;     // [+]
    inline constexpr uintptr_t ClientSpottingTargetComponentData_88 = 0x88;     // [+]

    // ============================================================
    // Resource Manager
    // ============================================================
    inline constexpr uintptr_t ResourceManager_LookupDataContainer_48 = 0x48;   // [+]
    inline constexpr uintptr_t ResourceManager_LookupDataContainer_20 = 0x20;   // [+]
    inline constexpr uintptr_t CommonPublicChannels_Array = 0x20;               // [+]
    inline constexpr uintptr_t DataContainer_Name = 0x18;                       // [+]
    inline constexpr uintptr_t DataContainer_Hash = 0x20;                       // [+]

    // ============================================================
    // Constants
    // ============================================================
    inline constexpr size_t MAX_PLAYERCOUNT = 129;
}