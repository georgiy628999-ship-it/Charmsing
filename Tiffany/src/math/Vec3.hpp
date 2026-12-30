#pragma once

#include <cmath>

namespace Tiffany::Math {

struct Vec2 {
    float x{};
    float y{};
};

struct Vec3 {
    float x{};
    float y{};
    float z{};

    Vec3 operator+(const Vec3& v) const noexcept {
        return {x + v.x, y + v.y, z + v.z};
    }

    Vec3 operator-(const Vec3& v) const noexcept {
        return {x - v.x, y - v.y, z - v.z};
    }

    Vec3 operator*(float s) const noexcept {
        return {x * s, y * s, z * s};
    }

    float length() const noexcept {
        return std::sqrt(x*x + y*y + z*z);
    }

    bool finite() const noexcept {
        return std::isfinite(x) &&
               std::isfinite(y) &&
               std::isfinite(z);
    }
};

}
