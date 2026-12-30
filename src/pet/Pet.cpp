#include "Pet.h"
#include <camera.h>
#include "../core/Window.h"

Pet::Pet()
    : shader("../shaders/petShader.vert", "../shaders/petShader.frag"), model(CUBE, modelColor)
{

}

void Pet::update(const float& deltaTime) {
    if (!lookingAtTarget()) {
        rotateToTargetPos(deltaTime);
    }
    else {
        moveToTargetPos(deltaTime);
    }
}

void Pet::render(const Window& window, Camera& camera) {
    shader.use();

    shader.setVec3("viewDirection", camera.Front);
    shader.setFloat("material.shininess", 32);
    shader.setVec3("dirLight.direction", glm::vec3(-1.0f, -2.0f, -5.0f));
    shader.setVec3("dirLight.ambient", glm::vec3(0.3f));
    shader.setVec3("dirLight.diffuse", glm::vec3(0.7f, 0.7f, 0.7f));
    shader.setVec3("dirLight.specular", glm::vec3(0.2f));

    float aspect = window.getWindowAspect();

    glm::mat4 projection = camera.getProjection(aspect);
    glm::mat4 view = camera.GetViewMatrix();
    shader.setMat4("projection", projection);
    shader.setMat4("view", view);

    auto modelMat = glm::mat4(1.0f);
    modelMat = glm::translate(modelMat, cubePosition);
    modelMat = glm::rotate(modelMat, angle, glm::vec3(0.0f, 1.0f, 0.0f));
    modelMat = glm::scale(modelMat, glm::vec3(0.3f));
    shader.setMat4("model", modelMat);
    model.Draw(shader);
}

bool Pet::lookingAtTarget() {
    glm::vec3 difference = targetPosition - cubePosition;
    difference.y = 0.0f;

    if (glm::length(difference) < 0.0001f) return true;

    glm::vec3 direction = glm::normalize(difference);

    const float tolerance = glm::radians(1.0f);

    return glm::dot(direction, cubeFront) > std::cos(tolerance);
}

void Pet::moveToTargetPos(const float& deltaTime) {
    glm::vec3 difference = targetPosition - cubePosition;

    float distance = glm::length(difference);
    float step = petSpeed * deltaTime;

    if (distance <= step) {
        cubePosition = targetPosition;
    }
    else {
        glm::vec3 direction = difference / distance;
        cubePosition += direction * step;
    }
}

void Pet::rotateToTargetPos(const float& deltaTime) {
    glm::vec3 difference = targetPosition - cubePosition;

    if (glm::length(difference) < 0.0001f) return;

    float targetAngle = std::atan2(difference.x, difference.z);

    float angleDifference = std::remainder(
        targetAngle - angle, tau
    );

    float step = petRotationSpeed * deltaTime;

    if (std::abs(angleDifference) <= step) {
        angle = targetAngle;
    }
    else {
        angle += glm::sign(angleDifference) * step;
    }

    cubeFront = glm::vec3(std::sin(angle), 0.0f, std::cos(angle));
}

void Pet::setTargetPosition(glm::vec3 pos) {
    targetPosition = pos;
}
