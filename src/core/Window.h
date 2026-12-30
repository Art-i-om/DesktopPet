#pragma once

#include "GLFW/glfw3.h"

class Window {
public:
    Window(int width, int height);
    ~Window();

    Window(const Window&) = delete;
    Window& operator=(const Window&) = delete;

    [[nodiscard]] int getWidth() const;
    [[nodiscard]] int getHeight() const;

    GLFWwindow* getWindow() const;
    float getWindowAspect() const;

    bool shouldClose();

    static void framebufferSizeCallback(GLFWwindow* window, int width, int height);

private:
    GLFWwindow* window;

    int width = 1200;
    int height = 1000;
};