// IngameHooks.h
#pragma once
#include <windows.h>
#include <cstdint>
#include "Offsets.h"
#include "GlobalDefines.h"  // JÁ ESTÁ CORRETO

// Forward declaration da função principal
void InternalMain(INTERNAL_DATA* data);

// Função original
typedef __int64(__fastcall* IngameConsolePreFrame_t)(__int64, float, char);

// Nosso hook
__declspec(noinline) __int64 __fastcall IngameConsole__preFrame_hook(__int64 _this, float _deltaTime, char a3) {
    INTERNAL_DATA* Data = GetInternalData();
    if (Data) {
        Data->m_UpTime += _deltaTime;
        Data->m_DeltaTime = _deltaTime;
    }

    if (InternalMain) {
        InternalMain(Data);
    }

    static auto original = (IngameConsolePreFrame_t)(
        *(uint64_t*)(Offsets::IngameConsole__vftable + Offsets::IngameConsole__PreFrame)
        );
    return original(_this, _deltaTime, a3);
}