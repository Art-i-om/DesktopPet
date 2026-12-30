#pragma once
#include <memory>

#include "GLFW/glfw3.h"
#include <glad/glad.h>

#include "camera.h"
#include "../pet/Pet.h"
#include "../input/Input.h"
#include "../core/Window.h"
#include "../graphics/Renderer.h"
#include "../pet/BehaviourSystem.h"

class Application {
public:
    Application(int windowWidth, int windowHeight);

    void run();

private:
    Window window;
    Camera camera;
    Renderer renderer;
    Pet pet;
    Input input;
    BehaviourSystem behaviourSystem;

    float deltaTime = 0.0f;

    void initialization();

    void update();
    void render();
};
