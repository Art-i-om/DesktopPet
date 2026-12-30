#pragma once

#include <shader.h>
#include <model.h>
#include <camera.h>
#include "../core/Window.h"

class Pet {
public:
    Pet() = default;

    void setTargetPosition(glm::vec3 pos);

    void update(float deltaTime);

    glm::vec3 getPosition() const;
    float getAngleRadians() const;

private:
    const float tau = 2 * glm::pi<float>();

    float angle = 0.0f; // angle given in radians
    const float petSpeed = 3.0f;
    const float petRotationSpeed = 2 * tau;

    glm::vec3 front = glm::vec3(0.0f, 0.0f, 1.0f);
    glm::vec3 position = glm::vec3(0.0f);
    glm::vec3 targetPosition = position;

    void moveToTargetPos(float deltaTime);
    void rotateToTargetPos(float deltaTime);
    bool lookingAtTarget();
};