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
        glfwTerminate();
        throw std::runtime_error(
            "Failed to create GLFW window"
        );
    }
    glfwMakeContextCurrent(window);
    glfwSetFramebufferSizeCallback(window, framebufferSizeCallback);

    if (!gladLoadGLLoader(reinterpret_cast<GLADloadproc>(glfwGetProcAddress))) {
        glfwTerminate();
        throw std::runtime_error(
            "Failed to init GLAD"
        );
    }

    glEnable(GL_DEPTH_TEST);
}

Window::~Window() {
    glfwDestroyWindow(window);
    glfwTerminate();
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
    int w, h;

    glfwGetFramebufferSize(window, &w, &h);

    if (w <= 0 || h <= 0) return 1.0f;

    return static_cast<float>(w) / static_cast<float>(h);
}
