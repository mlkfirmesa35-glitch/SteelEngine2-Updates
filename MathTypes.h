// MathTypes.h
#pragma once
#include <windows.h>
#include <cstdint>
#include <xmmintrin.h>
#include <cmath>
#include <algorithm>

// ============================================================
// Estruturas Matemáticas Básicas (APENAS UMA VEZ NO PROJETO)
// ============================================================

struct Vector2 {
    float X, Y;
    Vector2(float x = 0, float y = 0) : X(x), Y(y) {}
};

struct Vector3 {
    float X, Y, Z;
    Vector3(float x = 0, float y = 0, float z = 0) : X(x), Y(y), Z(z) {}

    float Length() const { return sqrt(X * X + Y * Y + Z * Z); }
    Vector3 Normalized() const {
        float len = Length();
        if (len < 0.0001f) return Vector3(0, 0, 0);
        return Vector3(X / len, Y / len, Z / len);
    }
};

struct Vector4 {
    float X, Y, Z, W;
    Vector4(float x = 0, float y = 0, float z = 0, float w = 0) : X(x), Y(y), Z(z), W(w) {}

    __m128 ToM128() const {
        return _mm_set_ps(W, Z, Y, X);
    }

    static Vector4 FromM128(__m128 v) {
        float f[4];
        _mm_storeu_ps(f, v);
        return Vector4(f[0], f[1], f[2], f[3]);
    }
};

struct Matrix4x4 {
    union {
        struct {
            __m128 r[4];
        };
        float m[4][4];
    };

    Matrix4x4() {
        r[0] = _mm_setr_ps(1, 0, 0, 0);
        r[1] = _mm_setr_ps(0, 1, 0, 0);
        r[2] = _mm_setr_ps(0, 0, 1, 0);
        r[3] = _mm_setr_ps(0, 0, 0, 1);
    }
};

// ============================================================
// Funções Auxiliares
// ============================================================

inline BOOL IsTransformMatrixIdentity(const Matrix4x4& mat) {
    return (mat.m[0][0] == 1.0f && mat.m[1][1] == 1.0f &&
        mat.m[2][2] == 1.0f && mat.m[3][3] == 1.0f);
}

inline __m128 GetAABBCenter(const Matrix4x4& _Transform, const __m128& _AABBMin, const __m128& _AABBMax) {
    const float f32_0_5 = 0.5f;

    __m128 V;
    V.m128_f32[0] = _Transform.r[3].m128_f32[0] +
        (_Transform.r[0].m128_f32[0] * (_AABBMax.m128_f32[0] + _AABBMin.m128_f32[0]) * f32_0_5) +
        (_Transform.r[1].m128_f32[0] * (_AABBMax.m128_f32[1] + _AABBMin.m128_f32[1]) * f32_0_5) +
        (_Transform.r[2].m128_f32[0] * (_AABBMax.m128_f32[2] + _AABBMin.m128_f32[2]) * f32_0_5);

    V.m128_f32[1] = _Transform.r[3].m128_f32[1] +
        (_Transform.r[0].m128_f32[1] * (_AABBMax.m128_f32[0] + _AABBMin.m128_f32[0]) * f32_0_5) +
        (_Transform.r[1].m128_f32[1] * (_AABBMax.m128_f32[1] + _AABBMin.m128_f32[1]) * f32_0_5) +
        (_Transform.r[2].m128_f32[1] * (_AABBMax.m128_f32[2] + _AABBMin.m128_f32[2]) * f32_0_5);

    V.m128_f32[2] = _Transform.r[3].m128_f32[2] +
        (_Transform.r[0].m128_f32[2] * (_AABBMax.m128_f32[0] + _AABBMin.m128_f32[0]) * f32_0_5) +
        (_Transform.r[1].m128_f32[2] * (_AABBMax.m128_f32[1] + _AABBMin.m128_f32[1]) * f32_0_5) +
        (_Transform.r[2].m128_f32[2] * (_AABBMax.m128_f32[2] + _AABBMin.m128_f32[2]) * f32_0_5);

    V.m128_f32[3] = 0.0f;
    return V;
}

inline unsigned int fnv1a_32_hash(const char* str) {
    const unsigned int FNV_32_PRIME = 0x01000193;
    const unsigned int FNV_32_OFFSET_BASIS = 0x811c9dc5;

    unsigned int hash = FNV_32_OFFSET_BASIS;
    while (*str) {
        hash ^= *str++;
        hash *= FNV_32_PRIME;
    }
    return hash;
}