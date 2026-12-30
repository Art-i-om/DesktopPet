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
    input.update();
    input.processInput();
}

void Application::update() {
    if (input.isKeyPressed(GLFW_KEY_W)) {
        std::cout << "W pressed\n";
    }
}

void Application::render() {
    glClearColor(0.15f, 0.15f, 0.2f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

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
