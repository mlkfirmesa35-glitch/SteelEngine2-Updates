#pragma once
#include "Vector.hpp"
#include <windows.h>
#include <cstdint>

class VMatrix {
public:
    float m[4][4];

    bool WorldToScreen(Vector3 world, Vector2& screen, int width, int height) {
        float w = m[3][0] * world.x + m[3][1] * world.y + m[3][2] * world.z + m[3][3];

        if (w < 0.01f) return false;

        float x = m[0][0] * world.x + m[0][1] * world.y + m[0][2] * world.z + m[0][3];
        float y = m[1][0] * world.x + m[1][1] * world.y + m[1][2] * world.z + m[1][3];

        float invw = 1.0f / w;
        x *= invw;
        y *= invw;

        float x_res = width / 2.0f;
        float y_res = height / 2.0f;

        x_res += 0.5f * x * width + 0.5f;
        y_res -= 0.5f * y * height + 0.5f;

        screen.x = x_res;
        screen.y = y_res;
        return true;
    }
};