#pragma once

#include <shader.h>
#include <model.h>
#include <camera.h>
#include "../core/Window.h"

class Pet {
public:
    Pet();

    void setTargetPosition(glm::vec3 pos);

    void update(const float& deltaTime);
    void render(const Window& window, Camera& camera);

private:
    const float tau = 2 * glm::pi<float>();

    float angle = 0.0f;
    const float petSpeed = 3.0f;
    const float petRotationSpeed = 2 * tau;

    Color modelColor = Color::from_hex(0xC1D3C5);

    Shader shader;
    Model model;

    glm::vec3 cubeFront = glm::vec3(0.0f, 0.0f, 1.0f);
    glm::vec3 cubePosition = glm::vec3(0.0f);
    glm::vec3 targetPosition = cubePosition;

    void moveToTargetPos(const float& deltaTime);
    void rotateToTargetPos(const float& deltaTime);
    bool lookingAtTarget();
};