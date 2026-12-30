#pragma once
#include <memory>

#include "GLFW/glfw3.h"
#include <glad/glad.h>
#include "../pet/Pet.h"
#include "../input/Input.h"
#include "../core/Window.h"

class Application {
public:
    Application(int windowWidth, int windowHeight);

    void run();

private:
    std::unique_ptr<Window> window;
    std::unique_ptr<Pet> pet;
    Input input;

    float deltaTime = 0.0f;
    float lastFrame = 0.0f;

    void initialization();

    void processEvents();
    void update();
    void render();
};
