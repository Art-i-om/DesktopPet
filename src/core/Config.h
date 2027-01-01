#pragma once

namespace Config {
    namespace Constants {
        inline constexpr float TAU = 6.28318530718f; // 2 * pi
    }

    namespace Behaviour {
        inline constexpr float IDLE_DURATION = 5.0f;
    }

    namespace Movement {
        inline constexpr float SPEED = 3.f;
        inline constexpr float ROTATION_SPEED = 12.5663706144f; // 4 * pi
        inline constexpr float ROTATION_TOLERANCE = 0.0174532925f; // 1 degree in radians
    }

    namespace Rendering {
        inline constexpr float PET_SCALE = 0.3f;
    }

    namespace Debug {
#ifdef NDEBUG
    inline constexpr bool ENABLED = false;
#else
    inline constexpr bool ENABLED = true;
#endif

        inline constexpr bool LOG_STATE_TRANSITIONS = ENABLED && true;
    }

    namespace AI {
        inline constexpr char API_URL[] = "https://api.openai.com/v1/responses";
        inline constexpr char MODELS_URL[] = "https://api.openai.com/v1/models";

        inline constexpr char MODEL[] = "gpt-6-luna";
        inline constexpr char REASONING_EFFORT[] = "none";

        inline constexpr int MAX_OUTPUT_TOKENS = 512;
        inline constexpr int REQUEST_TIMEOUT = 30;
    }
}