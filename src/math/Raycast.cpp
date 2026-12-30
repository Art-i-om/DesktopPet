#include "Raycast.h"
#include "../core/Window.h"

glm::vec3 Raycast::screenToWorldPoint(Camera& camera, Window& window, glm::vec2 screenPos) {
    int width, height;
    glfwGetWindowSize(window.getWindow(), &width, &height);

    int fbWidth, fbHeight;
    glfwGetFramebufferSize(window.getWindow(), &fbWidth, &fbHeight);

    float x = screenPos.x * fbWidth / width;
    float y = (height - screenPos.y) * fbHeight / height;

    glm::vec4 viewport(0, 0, fbWidth, fbHeight);

    glm::mat4 view = camera.GetViewMatrix();
    glm::mat4 projection = camera.getProjection(window.getWindowAspect());

    glm::vec3 nearPoint = glm::unProject(
        glm::vec3(x, y, 0.0f),
        view, projection, viewport
    );

    glm::vec3 farPoint = glm::unProject(
        glm::vec3(x, y, 1.0f),
        view, projection, viewport
    );

    glm::vec3 direction = glm::normalize(farPoint - nearPoint);

    float t = -nearPoint.y / direction.y;

    glm::vec3 result = nearPoint + direction * t;
    result.y = 0.0f;
    return result;
}
