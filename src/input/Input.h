#pragma once

#include <unordered_map>
#include <glm/glm.hpp>
#include "../core/Window.h"

class Input {
public:
    Input(Window* window);

    void update();
    void processInput();

    bool isKeyPressed(int key) const;
    bool isKeyReleased(int key) const;
    bool isKeyHeld(int key) const;

    bool isMousePressed(int key) const;
    bool isMouseReleased(int key) const;
    bool isMouseHeld(int key) const;

    glm::vec2 getMousePosition() const;

private:
    Window* window;

    std::unordered_map<int, bool> keyCurrent;
    std::unordered_map<int, bool> keyPrevious;

    std::unordered_map<int, bool> mouseCurrent;
    std::unordered_map<int, bool> mousePrevious;

    glm::vec2 mousePos;
    glm::vec2 mousePrevPos;

    float scrollDelta = 0.0f;
    float scrollDeltaNext = 0.0f;
};
