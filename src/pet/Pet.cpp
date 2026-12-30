#include "Pet.h"
#include <camera.h>

#include "../core/Config.h"
#include "../core/Window.h"

void Pet::update(float deltaTime) {
    if (!lookingAtTarget()) {
        rotateToTargetPos(deltaTime);
    }
    else {
        moveToTargetPos(deltaTime);
    }
}

bool Pet::lookingAtTarget() {
    glm::vec3 difference = targetPosition - position;
    difference.y = 0.0f;

    if (glm::length(difference) < 0.0001f) return true;

    glm::vec3 direction = glm::normalize(difference);

    return glm::dot(direction, front) > std::cos(Config::Movement::ROTATION_TOLERANCE);
}

void Pet::moveToTargetPos(float deltaTime) {
    glm::vec3 difference = targetPosition - position;

    float distance = glm::length(difference);
    float step = petSpeed * deltaTime;

    if (distance <= step) {
        position = targetPosition;
    }
    else {
        glm::vec3 direction = difference / distance;
        position += direction * step;
    }
}

void Pet::rotateToTargetPos(float deltaTime) {
    glm::vec3 difference = targetPosition - position;

    if (glm::length(difference) < 0.0001f) return;

    float targetAngle = std::atan2(difference.x, difference.z);

    float angleDifference = std::remainder(
        targetAngle - angle, Config::Constants::TAU
    );

    float step = petRotationSpeed * deltaTime;

    if (std::abs(angleDifference) <= step) {
        angle = targetAngle;
    }
    else {
        angle += glm::sign(angleDifference) * step;
    }

    front = glm::vec3(std::sin(angle), 0.0f, std::cos(angle));
}

void Pet::setTargetPosition(glm::vec3 pos) {
    targetPosition = pos;
}

void Pet::setState(PetState newState, const char* reason) {
    if (state == newState) return;

    if constexpr (Config::Debug::LOG_STATE_TRANSITIONS) {
        std::cout << "[Pet] "
        << state << " -> "
        << newState
        << " | " << reason << '\n';
    }

    state = newState;
}

float Pet::getAngleRadians() const {
    return angle;
}

glm::vec3 Pet::getPosition() const {
    return position;
}

PetState Pet::getState() const {
    return state;
}

bool Pet::atTarget() {
    return position == targetPosition;
}
