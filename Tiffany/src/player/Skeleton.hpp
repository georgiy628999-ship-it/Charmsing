#pragma once

#include "../math/Vec3.hpp"
#include <array>
#include <cstddef>

namespace Tiffany::Player {

enum class Bone : std::size_t {
    Head,
    Neck,
    Chest,
    Pelvis,
    LeftShoulder,
    LeftElbow,
    LeftHand,
    RightShoulder,
    RightElbow,
    RightHand,
    LeftKnee,
    LeftFoot,
    RightKnee,
    RightFoot,
    Count
};

struct Skeleton {
    std::array<Math::Vec3,
        static_cast<std::size_t>(Bone::Count)> bones{};

    std::array<bool,
        static_cast<std::size_t>(Bone::Count)> valid{};

    bool get(Bone bone, Math::Vec3& out) const noexcept {
        const auto i = static_cast<std::size_t>(bone);

        if (i >= bones.size() || !valid[i])
            return false;

        if (!bones[i].finite())
            return false;

        out = bones[i];
        return true;
    }
};

}
