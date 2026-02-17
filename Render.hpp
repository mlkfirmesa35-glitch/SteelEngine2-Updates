#pragma once
#include <windows.h>
#include <cstdint>
#include "imgui.h"
#include "Vector.hpp"

namespace Render {
    // Desenha uma linha (usado para Snaplines)
    inline void DrawLine(float x1, float y1, float x2, float y2, ImU32 color, float thickness) {
        ImGui::GetBackgroundDrawList()->AddLine(ImVec2(x1, y1), ImVec2(x2, y2), color, thickness);
    }

    // Desenha um retângulo (usado para as Boxes dos inimigos)
    inline void DrawBox(float x, float y, float w, float h, ImU32 color, float thickness) {
        ImGui::GetBackgroundDrawList()->AddRect(ImVec2(x, y), ImVec2(x + w, y + h), color, 0.0f, 0, thickness);
    }

    // Desenha texto (usado para Nomes/Distância)
    inline void DrawString(float x, float y, const char* text, ImU32 color) {
        ImGui::GetBackgroundDrawList()->AddText(ImVec2(x, y), color, text);
    }
}