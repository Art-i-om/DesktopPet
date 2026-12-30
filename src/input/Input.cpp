#include "Input.h"

Input::Input(Window* window)
    : window(window)
{
    glfwSetWindowUserPointer(window->getWindow(), this);

    glfwSetKeyCallback(window->getWindow(), [](GLFWwindow* window, int key, int scancode, int action, int mods) {
        if (key == GLFW_KEY_UNKNOWN) return;
        auto* input = static_cast<Input*>(glfwGetWindowUserPointer(window));
        if (action == GLFW_PRESS) input->keyCurrent[key] = true;
        else if (action == GLFW_RELEASE) input->keyCurrent[key] = false;
    });

    glfwSetMouseButtonCallback(window->getWindow(), [](GLFWwindow* window, int button, int action, int mods) {
        auto* input = static_cast<Input*>(glfwGetWindowUserPointer(window));
        if (action == GLFW_PRESS) input->mouseCurrent[button] = true;
        else if (action == GLFW_RELEASE) input->mouseCurrent[button] = false;
    });

    glfwSetScrollCallback(window->getWindow(), [](GLFWwindow* window, double xoffset, double yoffset) {
        auto* input = static_cast<Input*>(glfwGetWindowUserPointer(window));
        input->scrollDeltaNext += static_cast<float>(yoffset);
    });
}

void Input::update() {
    keyPrevious = keyCurrent;
    mousePrevious = mouseCurrent;
    mousePrevPos = mousePos;

    scrollDelta = scrollDeltaNext;
    scrollDeltaNext = 0.0f;
}

void Input::processInput() {
    glfwPollEvents();

    double xpos, ypos;
    glfwGetCursorPos(window->getWindow(), &xpos, &ypos);
    mousePos = glm::vec2(static_cast<float>(xpos), static_cast<float>(ypos));
}

bool Input::isKeyPressed(int key) const {
    auto cur = keyCurrent.find(key);
    auto prev = keyPrevious.find(key);

    bool curDown = cur != keyCurrent.end() && cur->second;
    bool prevDown = prev != keyPrevious.end() && prev->second;

    return curDown && !prevDown;
}

bool Input::isKeyHeld(int key) const {
    auto it = keyCurrent.find(key);
    return it != keyCurrent.end() && it->second;
}

bool Input::isKeyReleased(int key) const {
    auto cur = keyCurrent.find(key);
    auto prev = keyPrevious.find(key);

    bool curDown = cur != keyCurrent.end() && cur->second;
    bool prevDown = prev != keyPrevious.end() && prev->second;

    return !curDown && prevDown;
}

bool Input::isMousePressed(int key) const {
    auto cur = mouseCurrent.find(key);
    auto prev = mousePrevious.find(key);

    bool curDown = cur != mouseCurrent.end() && cur->second;
    bool prevDown = prev != mousePrevious.end() && prev->second;

    return curDown && !prevDown;
}

bool Input::isMouseHeld(int key) const {
    auto it = mouseCurrent.find(key);
    return it != mousePrevious.end() && it->second;
}

bool Input::isMouseReleased(int key) const {
    auto cur = mouseCurrent.find(key);
    auto prev = mousePrevious.find(key);

    bool curDown = cur != mouseCurrent.end() && cur->second;
    bool prevDown = prev != mousePrevious.end() && prev->second;

    return !curDown && prevDown;
}

glm::vec2 Input::getMousePosition() const {
    return mousePos;
}
