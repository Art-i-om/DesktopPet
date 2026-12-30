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

    scrollDelta = 0.0f;

    glfwPollEvents();

    double xpos, ypos;
    glfwGetCursorPos(window->getWindow(), &xpos, &ypos);
    mousePos = glm::vec2(xpos, ypos);
}

bool Input::isKeyPressed(int key) const {
    return keyCurrent[key] && !keyPrevious[key];
}

bool Input::isKeyHeld(int key) const {
    return keyCurrent[key];
}

bool Input::isKeyReleased(int key) const {
    return !keyCurrent[key] && keyPrevious[key];
}

bool Input::isMousePressed(int key) const {
    return mouseCurrent[key] && !mousePrevious[key];
}

bool Input::isMouseHeld(int key) const {
    return mouseCurrent[key];
}

bool Input::isMouseReleased(int key) const {
    return !mouseCurrent[key] && mousePrevious[key];
}

glm::vec2 Input::getMousePosition() const {
    return mousePos;
}
