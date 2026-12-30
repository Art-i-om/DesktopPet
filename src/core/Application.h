#pragma once
#include <memory>

#include "GLFW/glfw3.h"
#include <glad/glad.h>

#include "camera.h"
#include "../pet/Pet.h"
#include "../input/Input.h"
#include "../core/Window.h"
#include "../graphics/Renderer.h"

class Application {
public:
    Application(int windowWidth, int windowHeight);

    void run();

private:
    Renderer renderer;
    Pet pet;
    Window window;
    Input input;
    Camera camera;

    float deltaTime = 0.0f;

    void initialization();

    void processEvents();
    void update();
    void render();
};
