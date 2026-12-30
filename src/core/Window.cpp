#include "Window.h"
#include <iostream>
#include <glad/glad.h>

Window::Window(int width, int height)
    : width(width), height(height)
{
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    window = glfwCreateWindow(width, height, "Desktop Pet", nullptr, nullptr);

    if (window == nullptr) {
        std::cout << "Failed to create GLFW window" << std::endl;
        glfwTerminate();
        return;
    }
    glfwMakeContextCurrent(window);
    glfwSetFramebufferSizeCallback(window, framebufferSizeCallback);
}

int Window::getWidth() const {
    return width;
}

int Window::getHeight() const {
    return height;
}

bool Window::shouldClose() {
    return glfwWindowShouldClose(window);
}

void Window::framebufferSizeCallback(GLFWwindow* window, int width, int height) {
    glViewport(0, 0, width, height);
}

GLFWwindow *Window::getWindow() const {
    return window;
}

float Window::getWindowAspect() const {
    return static_cast<float>(width) / height;
}
