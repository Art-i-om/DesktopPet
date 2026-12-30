#include "../core/Application.h"
#include <iostream>

Application::Application(int windowWidth, int windowHeight)
    : window(std::make_unique<Window>(windowWidth, windowHeight)), input(window.get())
{
    if (!gladLoadGLLoader(reinterpret_cast<GLADloadproc>(glfwGetProcAddress))) {
        std::cout << "Failed to initialize GLAD" << std::endl;
        return;
    }

    glEnable(GL_DEPTH_TEST);
}

void Application::initialization() {

}

void Application::processEvents() {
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
