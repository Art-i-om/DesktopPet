#include "../core/Application.h"
#include <iostream>

Application::Application(int windowWidth, int windowHeight)
    : window(std::make_unique<Window>(windowWidth, windowHeight)), input(window.get())
{
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    if (!gladLoadGLLoader(reinterpret_cast<GLADloadproc>(glfwGetProcAddress))) {
        std::cout << "Failed to initialize GLAD" << std::endl;
        return;
    }

    glEnable(GL_DEPTH_TEST);
}

void Application::initialization() {

}

void Application::processEvents() {
    // TODO: implement Input class
}

void Application::update() {

}

void Application::render() {
    glfwSwapBuffers(window->getWindow());
}

void Application::run() {
    initialization();
    while (!window->shouldClose()) {
        const auto currentFrame = static_cast<float>(glfwGetTime());
        deltaTime = currentFrame - lastFrame;
        lastFrame = currentFrame;

        processEvents();
        update();
        render();
    }
}
