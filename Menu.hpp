#pragma once
#include <windows.h>
#include <cstdint>
#include "imgui.h"
#include "Globals.h"

namespace Menu {
    inline void Render() {
        if (!Globals::menu_opened) return;

        ImGui::SetNextWindowSize(ImVec2(400, 300), ImGuiCond_FirstUseEver);
        ImGui::Begin("Steel Engine | Battlefield 6", &Globals::menu_opened);

        if (ImGui::BeginTabBar("Tabs")) {
            if (ImGui::BeginTabItem("Visuals")) {
                ImGui::Checkbox("Enable ESP", &g_config.esp_enabled);
                ImGui::Checkbox("Box ESP", &g_config.esp_box);
                ImGui::Checkbox("Snaplines", &g_config.esp_lines);
                ImGui::EndTabItem();
            }
            if (ImGui::BeginTabItem("Aimbot")) {
                ImGui::SliderFloat("FOV Radius", &g_config.fov, 1.0f, 180.0f);
                ImGui::EndTabItem();
            }
            ImGui::EndTabBar();
        }
        ImGui::End();
    }
}