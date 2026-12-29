#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <camera.h>
#include <shader.h>
#include <model.h>

#include <iostream>

void framebuffer_size_callback(GLFWwindow* window, int width, int height);
void processInput(GLFWwindow* window);
void mouse_button_callback(GLFWwindow* window, int button, int action, int mods);

void moveToTargetPos();

const unsigned int SCR_WIDTH = 1200;
const unsigned int SCR_HEIGHT = 1000;

Color backgroundColor = Color::fromFloat(0.15f, 0.15f, 0.2f);
Color modelColor = Color::from_hex(0xC1D3C5);

float deltaTime = 0.0f;
float lastFrame = 0.0f;

Camera camera(
    glm::vec3(5.0f, 5.0f, 5.0f),
    glm::vec3(0.0f, 1.0f, 0.0f),
    -135.0f,
    -35.264f
);

const float petSpeed = 5.0f;
auto cubePosition = glm::vec3(0.0f);

auto targetPosition = cubePosition;

int main() {
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow* window = glfwCreateWindow(SCR_WIDTH, SCR_HEIGHT, "Desktop Pet", nullptr, nullptr);

    if (window == nullptr) {
        std::cout << "Failed to create GLFW window" << std::endl;
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);
    glfwSetMouseButtonCallback(window, mouse_button_callback);

    if (!gladLoadGLLoader(reinterpret_cast<GLADloadproc>(glfwGetProcAddress))) {
        std::cout << "Failed to initialize GLAD" << std::endl;
        return -1;
    }

    glEnable(GL_DEPTH_TEST);

    Shader shader("../shaders/petShader.vert", "../shaders/petShader.frag");

    Model cube(CUBE, modelColor);

    while (!glfwWindowShouldClose(window)) {
        float currentFrame = static_cast<float>(glfwGetTime());
        deltaTime = currentFrame - lastFrame;
        lastFrame = currentFrame;

        processInput(window);

        moveToTargetPos();

        glClearColor(backgroundColor.r, backgroundColor.g, backgroundColor.b, backgroundColor.a);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        shader.use();

        shader.setVec3("viewDirection", camera.Front);
        shader.setFloat("material.shininess", 32);
        shader.setVec3("dirLight.direction", glm::vec3(-1.0f, -2.0f, -5.0f));
        shader.setVec3("dirLight.ambient", glm::vec3(0.3f));
        shader.setVec3("dirLight.diffuse", glm::vec3(0.7f, 0.7f, 0.7f));
        shader.setVec3("dirLight.specular", glm::vec3(0.2f));

        float scale = 2.0f;
        float aspect = static_cast<float>(SCR_WIDTH) / static_cast<float>(SCR_HEIGHT);
        glm::mat4 projection = glm::ortho(
            -scale * aspect, scale * aspect,
            -scale, scale,
            0.1f, 100.0f
        );
        glm::mat4 view = camera.GetViewMatrix();
        shader.setMat4("projection", projection);
        shader.setMat4("view", view);

        auto model = glm::mat4(1.0f);
        model = glm::scale(model, glm::vec3(0.3f));
        model = glm::translate(model, cubePosition);
        shader.setMat4("model", model);
        cube.Draw(shader);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwDestroyWindow(window);
    glfwTerminate();

    return 0;
}

void framebuffer_size_callback(GLFWwindow* window, int width, int height)
{
    glViewport(0, 0, width, height);
}

void processInput(GLFWwindow *window) {
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) {
        glfwSetWindowShouldClose(window, true);
    }

    // if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
    //     cubePosition.z -= petSpeed * deltaTime;
    // if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
    //     cubePosition.z += petSpeed * deltaTime;
    // if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
    //     cubePosition.x -= petSpeed * deltaTime;
    // if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
    //     cubePosition.x += petSpeed * deltaTime;
}

void mouse_button_callback(GLFWwindow *window, int button, int action, int mods) {
    if (button == GLFW_MOUSE_BUTTON_LEFT) {
        if (action == GLFW_PRESS) {
            double xpos, zpos;
            glfwGetCursorPos(window, &xpos, &zpos);

            targetPosition = glm::vec3(static_cast<float>(xpos), 0.0f, static_cast<float>(zpos));
        }
    }
}

void moveToTargetPos() {
    constexpr float epsilon = 10e-4;

    while (glm::length(targetPosition - cubePosition) > epsilon) {
        glm::vec3 direction = glm::normalize(targetPosition - cubePosition);
        cubePosition += direction * petSpeed * deltaTime;
    }
}
