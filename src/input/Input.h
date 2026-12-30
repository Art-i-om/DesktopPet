#pragma once

#include <unordered_map>
#include <array>
#include <glm/glm.hpp>
#include "../core/Window.h"

class Input {
public:
    Input(Window* window);

    void update();

    bool isKeyPressed(int key) const;
    bool isKeyReleased(int key) const;
    bool isKeyHeld(int key) const;

    bool isMousePressed(int key) const;
    bool isMouseReleased(int key) const;
    bool isMouseHeld(int key) const;

    glm::vec2 getMousePosition() const;

private:
    Window* window;

    std::array<bool, GLFW_KEY_LAST + 1> keyCurrent{};
    std::array<bool, GLFW_KEY_LAST + 1> keyPrevious{};

    std::array<bool, GLFW_MOUSE_BUTTON_LAST + 1> mouseCurrent{};
    std::array<bool, GLFW_MOUSE_BUTTON_LAST + 1> mousePrevious{};

    glm::vec2 mousePos;
    glm::vec2 mousePrevPos;

    float scrollDelta = 0.0f;
    float scrollDeltaNext = 0.0f;
};
