// GlobalDefines.h
#pragma once
#include <windows.h>
#include <cstdint>

struct INTERNAL_DATA {
    float m_UpTime;
    float m_DeltaTime;

    INTERNAL_DATA() : m_UpTime(0), m_DeltaTime(0) {}
};

inline INTERNAL_DATA* GetInternalData() {
    static INTERNAL_DATA data;
    return &data;
}