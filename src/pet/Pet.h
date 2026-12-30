#pragma once

#include <shader.h>
#include <model.h>
#include <camera.h>

#include "PetState.h"
#include "../core/Config.h"
#include "../core/Window.h"

class Pet {
public:
    Pet() = default;

    void setTargetPosition(glm::vec3 pos);
    void setState(PetState newState, const char* reason);

    void update(float deltaTime);

    glm::vec3 getPosition() const;
    float getAngleRadians() const;
    PetState getState() const;

    bool atTarget();

private:
    float angle = 0.0f; // angle given in radians
    const float petSpeed = Config::Movement::SPEED;
    const float petRotationSpeed = Config::Movement::ROTATION_SPEED;

    glm::vec3 front = glm::vec3(0.0f, 0.0f, 1.0f);
    glm::vec3 position = glm::vec3(0.0f);
    glm::vec3 targetPosition = position;

    PetState state = IDLE;

    void moveToTargetPos(float deltaTime);
    void rotateToTargetPos(float deltaTime);
    bool lookingAtTarget();
};