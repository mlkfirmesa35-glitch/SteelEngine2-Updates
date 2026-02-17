// CircularBuffer.h
#pragma once
#include <windows.h>
#include <cstdint>
#include <vector>
#include <cstddef>
#include <algorithm>
#include "MathTypes.h"

// Classe CircularBuffer genérica
template<typename T>
class CircularBuffer {
private:
    T* buffer;
    size_t capacity;
    size_t head;
    size_t tail;
    size_t count;

public:
    CircularBuffer(size_t _capacity) : capacity(_capacity), head(0), tail(0), count(0) {
        buffer = new T[capacity];
    }

    ~CircularBuffer() {
        delete[] buffer;
    }

    void Clear() {
        head = tail = count = 0;
    }

    bool IsFull() const { return count == capacity; }
    bool IsEmpty() const { return count == 0; }
    size_t Size() const { return count; }
    size_t Capacity() const { return capacity; }

    void Push(const T& item) {
        if (IsFull()) {
            tail = (tail + 1) % capacity;
        }
        else {
            count++;
        }
        buffer[head] = item;
        head = (head + 1) % capacity;
    }

    T Pop() {
        if (IsEmpty()) return T();
        T item = buffer[tail];
        tail = (tail + 1) % capacity;
        count--;
        return item;
    }

    T GetOldest() const {
        return IsEmpty() ? T() : buffer[tail];
    }

    T GetNewest() const {
        return IsEmpty() ? T() : buffer[(head - 1 + capacity) % capacity];
    }

    T GetAtIndex(size_t index) const {
        if (index >= count) return T();
        return buffer[(tail + index) % capacity];
    }

    std::vector<T> GetAll() const {
        std::vector<T> result;
        result.reserve(count);
        for (size_t i = 0; i < count; i++) {
            result.push_back(buffer[(tail + i) % capacity]);
        }
        return result;
    }
};

// Especialização para Vector4 com funções matemáticas
cclass Vector4Buffer : public CircularBuffer<Vector4>{
public:
    Vector4Buffer() : CircularBuffer<Vector4>(5) {}  // Construtor padrão com valor default
    Vector4Buffer(size_t capacity) : CircularBuffer<Vector4>(capacity) {}

    Vector4 GetMovingAverage() const {
        if (IsEmpty()) return Vector4(0, 0, 0, 0);

        __m128 sum = _mm_setzero_ps();
        for (size_t i = 0; i < Size(); i++) {
            Vector4 v = GetAtIndex(i);
            sum = _mm_add_ps(sum, v.ToM128());
        }

        __m128 scalar = _mm_set1_ps((float)Size());
        return Vector4::FromM128(_mm_div_ps(sum, scalar));
    }
}

    Vector4 GetWeightedAverage() const {
        if (IsEmpty()) return Vector4(0, 0, 0, 0);

        __m128 sum = _mm_setzero_ps();
        float totalWeight = 0;

        for (size_t i = 0; i < Size(); i++) {
            Vector4 v = GetAtIndex(i);
            __m128 v128 = v.ToM128();

            float weight = (float)(i + 1) / (float)Size();
            __m128 weight128 = _mm_set1_ps(weight);

            sum = _mm_add_ps(sum, _mm_mul_ps(v128, weight128));
            totalWeight += weight;
        }

        if (totalWeight < 0.001f) return Vector4(0, 0, 0, 0);

        __m128 scalar = _mm_set1_ps(totalWeight);
        __m128 result128 = _mm_div_ps(sum, scalar);

        return Vector4::FromM128(result128);
    }
};

// Estrutura original mantida para compatibilidade
typedef struct {
    __m128* buffer;
    size_t capacity;
    size_t head;
    size_t tail;
    size_t count;
} vec4_circular_buffer_t;

inline void vec4_cb_init(vec4_circular_buffer_t* cb, __m128* buf, size_t capacity) {
    cb->buffer = buf;
    cb->capacity = capacity;
    cb->head = 0;
    cb->tail = 0;
    cb->count = 0;
}

inline void vec4_cb_clear(vec4_circular_buffer_t* cb) {
    cb->head = 0;
    cb->tail = 0;
    cb->count = 0;
}

inline size_t vec4_cb_is_full(vec4_circular_buffer_t* cb) {
    return cb->count == cb->capacity;
}

inline size_t vec4_cb_is_empty(vec4_circular_buffer_t* cb) {
    return cb->count == 0;
}

inline void vec4_cb_push(vec4_circular_buffer_t* cb, const __m128 item) {
    if (vec4_cb_is_full(cb)) {
        cb->tail = (cb->tail + 1) % cb->capacity;
    }
    else {
        cb->count++;
    }
    cb->buffer[cb->head] = item;
    cb->head = (cb->head + 1) % cb->capacity;
}

inline void vec4_cb_pop(vec4_circular_buffer_t* cb) {
    if (vec4_cb_is_empty(cb)) return;
    cb->tail = (cb->tail + 1) % cb->capacity;
    cb->count--;
}

inline __m128 vec4_get_moving_average(vec4_circular_buffer_t* cb) {
    __m128 result = _mm_setzero_ps();
    if (vec4_cb_is_empty(cb)) return result;

    __m128 sum = _mm_setzero_ps();
    for (size_t i = 0; i < cb->count; i++) {
        size_t current_index = (cb->tail + i) % cb->capacity;
        __m128 current_entry = cb->buffer[current_index];
        sum = _mm_add_ps(sum, current_entry);
    }

    __m128 scalar_vector = _mm_set1_ps((float)cb->count);
    result = _mm_div_ps(sum, scalar_vector);
    return result;
}