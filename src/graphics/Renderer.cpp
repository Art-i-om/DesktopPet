#include "Renderer.h"

Renderer::Renderer()
    : petShader("../shaders/petShader.vert", "../shaders/petShader.frag"), petModel(CUBE, petColor)
{
}

void Renderer::render(const Pet &pet, Camera &camera, float aspectRatio) {
    petShader.use();

    petShader.setVec3("viewDirection", camera.Front);
    petShader.setFloat("material.shininess", 32);
    petShader.setVec3("dirLight.direction", glm::vec3(-1.0f, -2.0f, -5.0f));
    petShader.setVec3("dirLight.ambient", glm::vec3(0.3f));
    petShader.setVec3("dirLight.diffuse", glm::vec3(0.7f, 0.7f, 0.7f));
    petShader.setVec3("dirLight.specular", glm::vec3(0.2f));

    glm::mat4 projection = camera.getProjection(aspectRatio);
    glm::mat4 view = camera.GetViewMatrix();
    petShader.setMat4("projection", projection);
    petShader.setMat4("view", view);

    auto modelMat = glm::mat4(1.0f);
    modelMat = glm::translate(modelMat, pet.getPosition());
    modelMat = glm::rotate(modelMat, pet.getAngleRadians(), glm::vec3(0.0f, 1.0f, 0.0f));
    modelMat = glm::scale(modelMat, glm::vec3(Config::Rendering::PET_SCALE));
    petShader.setMat4("model", modelMat);

    petModel.Draw(petShader);
}
