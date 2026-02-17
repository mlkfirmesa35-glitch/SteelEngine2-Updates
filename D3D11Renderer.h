// D3D11Renderer.h
#pragma once
#include <d3d11.h>
#include "imgui.h"

struct RGBA {
    float R, G, B, A;
    RGBA(float r = 0, float g = 0, float b = 0, float a = 255) : R(r), G(g), B(b), A(a) {}
};

class D3D11Renderer {
public:
    void DrawLine(float x1, float y1, float x2, float y2, RGBA color, float thickness) {
        ImGui::GetBackgroundDrawList()->AddLine(
            ImVec2(x1, y1), ImVec2(x2, y2),
            ImColor(color.R / 255.f, color.G / 255.f, color.B / 255.f, color.A / 255.f), thickness
        );
    }

    void DrawBox(float x, float y, float w, float h, RGBA color, float thickness) {
        ImGui::GetBackgroundDrawList()->AddRect(
            ImVec2(x, y), ImVec2(x + w, y + h),
            ImColor(color.R / 255.f, color.G / 255.f, color.B / 255.f, color.A / 255.f), 0.0f, 0, thickness
        );
    }

    void DrawCircle(float centerX, float centerY, float radius, RGBA color, float thickness) {
        ImGui::GetBackgroundDrawList()->AddCircle(
            ImVec2(centerX, centerY),
            radius,
            ImColor(color.R / 255.f, color.G / 255.f, color.B / 255.f, color.A / 255.f),
            0,
            thickness
        );
    }
};