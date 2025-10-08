#pragma once
#include <cmath>

namespace nkentseu {
namespace math {

    struct Vector2 {
        float x, y;
        Vector2(float _x = 0.0f, float _y = 0.0f) : x(_x), y(_y) {}

        Vector2 operator+(const Vector2& other) const { return Vector2(x + other.x, y + other.y); }
        Vector2 operator-(const Vector2& other) const { return Vector2(x - other.x, y - other.y); }
        Vector2 operator*(float s) const { return Vector2(x * s, y * s); }
        Vector2& operator+=(const Vector2& other) { x += other.x; y += other.y; return *this; }

        float Magnitude() const { return std::sqrt(x * x + y * y); }
        Vector2 Normalized() const {
            float mag = Magnitude();
            return (mag == 0) ? Vector2() : Vector2(x / mag, y / mag);
        }
    };

} // namespace math
} // namespace nkentseu