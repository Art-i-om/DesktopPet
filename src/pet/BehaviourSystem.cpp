#include "BehaviourSystem.h"
#include <array>

void BehaviourSystem::update(Pet &pet, float deltaTime) {
    if (pet.getState() == DRAGGED) {
        stateTimer = 0.0f;
        return;
    }

    stateTimer += deltaTime;

    switch (pet.getState()) {
        // IDLE -> WALKING if pet waited for 5 seconds or user clicked in the window
        case IDLE:
            if (stateTimer >= 5.0f) {
                pet.setTargetPosition(pickRandomTargetPosition());
            }

            if (!pet.atTarget()) {
                changeState(pet, WALKING, "target position changed");
            }
            break;

        // WALKING -> IDLE if pet is at target
        case WALKING:
            if (pet.atTarget()) {
                changeState(pet, IDLE, "reached target");
            }
            break;

        // SLEEP -> IDLE after 5 seconds
        case SLEEPING:
            if (stateTimer >= 5.0f) {
                changeState(pet, IDLE, "sleeping timer expired");
            }
            break;

        default:
            break;
    }
}

glm::vec3 BehaviourSystem::pickRandomTargetPosition() {
    const std::array<glm::vec3, 4> randomPositions = {
        glm::vec3{3.33643f, 0.0f, 0.553257f},
        glm::vec3{0.533863f, 0.0f, 3.27744f},
        glm::vec3{-3.31566f, 0.0f, -0.515517f},
        glm::vec3{-0.608194f, 0.0f, -3.48753f}
    };

    std::uniform_int_distribution<int> dist(0, 3);
    int idx = dist(gen);

    return randomPositions[idx];
}

void BehaviourSystem::changeState(Pet &pet, PetState s, const char* reason) {
    pet.setState(s, reason);
    stateTimer = 0.0f;
}
