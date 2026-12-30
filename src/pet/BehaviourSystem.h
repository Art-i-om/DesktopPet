#pragma once

#include <random>

#include "Pet.h"

class BehaviourSystem {
public:
    void update(Pet& pet, float deltaTime);

private:
    glm::vec3 pickRandomTargetPosition();

    void changeState(Pet& pet, PetState s, const char* reason);

    inline static std::mt19937 gen{std::random_device{}()};

    float stateTimer = 0.0f;
};
