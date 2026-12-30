#include "../core/Application.h"
#include <iostream>
#include "../math/Raycast.h"

Application::Application(int windowWidth, int windowHeight)
    : window(std::make_unique<Window>(windowWidth, windowHeight)),
    input(std::make_unique<Input>(window.get())),
    camera(std::make_unique<Camera>(
    glm::vec3(5.0f, 5.0f, 5.0f),
    glm::vec3(0.0f, 1.0f, 0.0f),
    -135.0f,
    -35.264f
    ))
{
    if (!gladLoadGLLoader(reinterpret_cast<GLADloadproc>(glfwGetProcAddress))) {
        std::cout << "Failed to initialize GLAD" << std::endl;
        return;
    }

    glEnable(GL_DEPTH_TEST);
}

void Application::initialization() {
    pet = std::make_unique<Pet>();
}

void Application::processEvents() {
    input->update();
    input->processInput();
}

void Application::update() {
    if (input->isMouseHeld(GLFW_MOUSE_BUTTON_LEFT)) {
        auto clickPos = Raycast::screenToWorldPoint(*camera, *window, input->getMousePosition());

        pet->setTargetPosition(clickPos);
    }

    pet->update(deltaTime);
}

void Application::render() {
    glClearColor(0.15f, 0.15f, 0.2f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    pet->render(*window, *camera);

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
