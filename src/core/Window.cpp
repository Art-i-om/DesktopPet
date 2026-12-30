#include "Window.h"
#include <iostream>
#include <glad/glad.h>

Window::Window(int width, int height)
    : width(width), height(height)
{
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
