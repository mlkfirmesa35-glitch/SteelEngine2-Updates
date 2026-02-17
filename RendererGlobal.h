#pragma once
#include <windows.h>
#include <cstdint>

// Estrutura de dados interna (definida UMA ÚNICA VEZ)
struct INTERNAL_DATA {
    float m_UpTime;
    float m_DeltaTime;
    
    INTERNAL_DATA() : m_UpTime(0), m_DeltaTime(0) {}
};

// Função para obter dados internos
inline INTERNAL_DATA* GetInternalData() {
    static INTERNAL_DATA data;
    return &data;
}