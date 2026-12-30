#pragma once

#include <glm/glm.hpp>
#include <GLFW/glfw3.h>
#include <camera.h>
#include "../core/Window.h"

class Raycast {
public:
    static glm::vec3 screenToWorldPoint(Camera& camera, Window& window, glm::vec2 screenPos);
};