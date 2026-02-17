#pragma once
#include <windows.h>
#include <cstdint>
// ScopeData.h
#pragma once
#include "MathTypes.h"

struct ScopeData {
    // Matrices - 0x010 and 0x050
    Matrix4x4 InvViewProjMatrix;   // 0x010 (64 bytes)
    Matrix4x4 ScopeProjMatrix;     // 0x050 (64 bytes)

    // Vectors - 0x130 to 0x170
    Vector4 ConfigVectorA;          // 0x130
    Vector4 DistortionVectorU;      // 0x140
    Vector4 DistortionVectorV;      // 0x150
    Vector4 ConfigVectorB;          // 0x160

    // Scalars - various offsets
    float DivU;                     // 0x188
    float DivV;                     // 0x18C
    int Mode;                       // 0x1A0
    float DistortionScale;          // 0x1A4
    float InnerRadius;              // 0x1A8
    float Falloff;                  // 0x1AC
    int IsCircularRaw;              // 0x1BC
    byte IsEnabledRaw;              // 0x1C0

    // Properties
    bool IsCircularMode() const { return IsCircularRaw != 0; }
    bool IsEnabled() const { return IsEnabledRaw != 0; }
    bool IsScopeActive() const { return IsEnabled() && Mode == 2; }
};