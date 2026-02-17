#pragma once
#include <windows.h>
#include <cstdint>
#include "imgui.h"

namespace Menu {
    inline bool bOpened = true;
    inline bool bEsp = true;
    inline bool bBox = true;
    inline float fov = 90.0f;

    inline void Render() {
        if (!bOpened) return;

        ImGui::Begin("STEEL ENGINE | BF6", &bOpened);
        ImGui::Checkbox("Ativar ESP", &bEsp);
        ImGui::Checkbox("Desenhar Caixas", &bBox);
        ImGui::SliderFloat("FOV do Aimbot", &fov, 30.f, 180.f);
        ImGui::End();
    }
}