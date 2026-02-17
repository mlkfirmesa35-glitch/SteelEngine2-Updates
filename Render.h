#pragma once
#include <windows.h>
#include <cstdint>
#include "imgui.h"
#include "Vector.hpp"

namespace Render {
    inline void DrawLine(float x1, float y1, float x2, float y2, ImU32 color, float thickness) {
        ImGui::GetBackgroundDrawList()->AddLine(ImVec2(x1, y1), ImVec2(x2, y2), color, thickness);
    }

    inline void DrawBox(float x, float y, float w, float h, ImU32 color) {
        ImGui::GetBackgroundDrawList()->AddRect(ImVec2(x, y), ImVec2(x + w, y + h), color);
    }

    inline void DrawHealthBar(float x, float y, float h, int health) {
        ImU32 color = IM_COL32(0, 255, 0, 255); // Verde
        if (health < 30) color = IM_COL32(255, 0, 0, 255); // Vermelho se estiver baixo

        // Fundo da barra
        ImGui::GetBackgroundDrawList()->AddRectFilled(ImVec2(x, y), ImVec2(x + 3, y + h), IM_COL32(0, 0, 0, 255));
        // Vida atual
        float healthHeight = (health / 100.0f) * h;
        ImGui::GetBackgroundDrawList()->AddRectFilled(ImVec2(x, y + (h - healthHeight)), ImVec2(x + 3, y + h), color);
    }
}
