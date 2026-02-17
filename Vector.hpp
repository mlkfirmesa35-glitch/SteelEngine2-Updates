// MathTypes.h
#pragma once
#include <windows.h>
#include <cstdint>
#include <cmath>
#include <algorithm>

struct Vector2 {
    float X, Y;
    Vector2(float x = 0, float y = 0) : X(x), Y(y) {}
};

struct Vector3 {
    float X, Y, Z;
    Vector3(float x = 0, float y = 0, float z = 0) : X(x), Y(y), Z(z) {}

    static float Dot(const Vector3& a, const Vector3& b) {
        return a.X * b.X + a.Y * b.Y + a.Z * b.Z;
    }
};

struct Vector4 {
    float X, Y, Z, W;
    Vector4(float x = 0, float y = 0, float z = 0, float w = 0) : X(x), Y(y), Z(z), W(w) {}

    Vector4& operator/=(float scalar) {
        X /= scalar; Y /= scalar; Z /= scalar; W /= scalar;
        return *this;
    }
};

struct Matrix4x4 {
    float M00, M01, M02, M03;
    float M10, M11, M12, M13;
    float M20, M21, M22, M23;
    float M30, M31, M32, M33;
};