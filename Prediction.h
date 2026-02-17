#pragma once
#include <windows.h>
#include <cstdint>
#include <intrin.h>
#include "CircularBuffer.h"
#include "Offsets.h"

struct PredictionData {
    Vector4Buffer velocityBuffer;      // Buffer circular para velocidades
    __m128 prevPosition;               // Posição anterior
    float deltaTime;                    // Delta time acumulado

    PredictionData() : velocityBuffer(5), prevPosition(_mm_setzero_ps()), deltaTime(0.0f) {}
};

class VelocityPredictor {
private:
    static PredictionData predictions[64]; // Previsões para até 64 entidades
    static int maxEntities;

public:
    // Calcular velocidade preditiva com smoothing
    static __m128 PredictVelocity(__m128 currentPos, __m128 prevPos, float deltaTime) {
        if (deltaTime < 0.0001f) return _mm_setzero_ps();

        // Calcular deslocamento
        __m128 displacement = _mm_sub_ps(currentPos, prevPos);

        // Calcular velocidade
        __m128 velocity = _mm_div_ps(displacement, _mm_set1_ps(deltaTime));

        return velocity;
    }

    // Calcular velocidade com smoothing via buffer circular
    static __m128 PredictVelocitySmooth(int entityIndex, __m128 currentPos, float deltaTime) {
        if (entityIndex < 0 || entityIndex >= maxEntities)
            return _mm_setzero_ps();

        auto& pred = predictions[entityIndex];

        // Calcular velocidade atual
        __m128 velocity = PredictVelocity(currentPos, pred.prevPosition, deltaTime);

        // Adicionar ao buffer circular (convertendo para Vector4)
        Vector4 velVec(
            velocity.m128_f32[0],
            velocity.m128_f32[1],
            velocity.m128_f32[2],
            0.0f
        );
        pred.velocityBuffer.Push(velVec);

        // Obter média móvel
        Vector4 avgVel = pred.velocityBuffer.GetMovingAverage();

        // Atualizar posição anterior
        pred.prevPosition = currentPos;

        return _mm_set_ps(0, avgVel.Z, avgVel.Y, avgVel.X);
    }

    // Calcular posição futura baseada na velocidade
    static __m128 PredictFuturePosition(int entityIndex, __m128 currentPos, float futureTime) {
        if (entityIndex < 0 || entityIndex >= maxEntities)
            return currentPos;

        auto& pred = predictions[entityIndex];

        // Obter velocidade média do buffer
        Vector4 avgVel = pred.velocityBuffer.GetMovingAverage();

        // Prever posição futura
        __m128 futurePos;
        futurePos.m128_f32[0] = currentPos.m128_f32[0] + avgVel.X * futureTime;
        futurePos.m128_f32[1] = currentPos.m128_f32[1] + avgVel.Y * futureTime;
        futurePos.m128_f32[2] = currentPos.m128_f32[2] + avgVel.Z * futureTime;
        futurePos.m128_f32[3] = 1.0f;

        return futurePos;
    }

    // Atualizar previsão para uma entidade
    static void UpdatePrediction(int entityIndex, __m128 currentPos, float deltaTime) {
        if (entityIndex < 0 || entityIndex >= maxEntities) return;

        auto& pred = predictions[entityIndex];
        pred.deltaTime = deltaTime;

        PredictVelocitySmooth(entityIndex, currentPos, deltaTime);
    }

    // Inicializar previsões
    static void Initialize(int _maxEntities) {
        maxEntities = _maxEntities;
        // predictions já é inicializado pelo construtor padrão
    }

    // Limpar previsões
    static void ClearPredictions() {
        for (int i = 0; i < maxEntities; i++) {
            predictions[i] = PredictionData();
        }
    }
};

// Definição dos membros estáticos
PredictionData VelocityPredictor::predictions[64];
int VelocityPredictor::maxEntities = 64;