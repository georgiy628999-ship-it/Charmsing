#pragma once

#include "Vec3.hpp"
#include <array>
#include <cmath>

namespace Tiffany::Math {

struct Matrix4 {
    std::array<float, 16> m{};

    bool worldToScreen(
        const Vec3& pos,
        float width,
        float height,
        Vec2& out
    ) const noexcept {

        if (!pos.finite() ||
            !std::isfinite(width) ||
            !std::isfinite(height) ||
            width <= 0.0f ||
            height <= 0.0f) {
            return false;
        }

        const float clipW =
            m[12] * pos.x +
            m[13] * pos.y +
            m[14] * pos.z +
            m[15];

        if (!std::isfinite(clipW) || clipW <= 0.001f)
            return false;

        const float clipX =
            m[0] * pos.x +
            m[1] * pos.y +
            m[2] * pos.z +
            m[3];

        const float clipY =
            m[4] * pos.x +
            m[5] * pos.y +
            m[6] * pos.z +
            m[7];

        out.x = width * 0.5f * (1.0f + clipX / clipW);
        out.y = height * 0.5f * (1.0f - clipY / clipW);

        return std::isfinite(out.x) &&
               std::isfinite(out.y);
    }
};

}
