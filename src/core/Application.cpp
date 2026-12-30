#include "../core/Application.h"
#include <iostream>
#include "../math/Raycast.h"

Application::Application(int windowWidth, int windowHeight)
    : window(windowWidth, windowHeight),
    input(&window),
    camera(
    glm::vec3(5.0f, 5.0f, 5.0f),
    glm::vec3(0.0f, 1.0f, 0.0f),
    -135.0f,
    -35.264f
    )
{
}

void Application::initialization() {
}

void Application::processEvents() {

}

void Application::update() {
    input.update();

    if (input.isMousePressed(GLFW_MOUSE_BUTTON_LEFT)) {
        auto clickPos = Raycast::screenToWorldPoint(camera, window, input.getMousePosition());

        pet.setTargetPosition(clickPos);
    }

    pet.update(deltaTime);
}

void Application::render() {
    glClearColor(0.15f, 0.15f, 0.2f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    renderer.render(pet, camera, window.getWindowAspect());

    glfwSwapBuffers(window.getWindow());
}

void Application::run() {
    initialization();

    double lastFrame = glfwGetTime();

    while (!window.shouldClose()) {
        const double currentFrame = glfwGetTime();
        deltaTime = static_cast<float>(currentFrame - lastFrame);
        lastFrame = currentFrame;

        processEvents();
        update();
        render();
    }
}
