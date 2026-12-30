#pragma once

namespace Config {
    namespace Constants {
        inline constexpr float TAU = 2 * glm::pi<float>();
    }

    namespace Behaviour {
        inline constexpr float IDLE_DURATION = 5.0f;
    }

    namespace Movement {
        inline constexpr float SPEED = 3.f;
        inline constexpr float ROTATION_SPEED = 2 * Constants::TAU;
        inline constexpr float TARGET_TOLERANCE = 0.0174532925f;
    }

    namespace Rendering {
        inline constexpr float PET_SCALE = 0.3f;
    }
}