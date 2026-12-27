#include "shader.h"
#include "camera.h"

#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include <iostream>

void framebuffer_size_callback(GLFWwindow *window, int width, int height);
void mouse_callback(GLFWwindow* window, double xpos, double ypos);
void scroll_callback(GLFWwindow* window, double xoffset, double yoffset);
void process_input(GLFWwindow *window);

const unsigned int SCR_WIDTH = 1200;
const unsigned int SCR_HEIGHT = 800;

const glm::vec4 BG_COLOR(0.2f, 0.5f, 0.6f, 1.0f);

Camera camera(glm::vec3(0.0f, 0.0f, 3.0f));
float lastX = SCR_WIDTH / 2.0f;
float lastY = SCR_HEIGHT / 2.0f;
bool firstMouse = true;

float deltaTime = 0.0f;
float lastFrame = 0.0f;

int main() 
{
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

#ifdef __APPLE__
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
#endif

    GLFWwindow *window = glfwCreateWindow(SCR_WIDTH, SCR_HEIGHT, "LearnOpenGL", NULL, NULL);
    if (window == NULL) 
    {
        std::cout << "Failed to create GLFW window" << std::endl;
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) 
    {
        std::cout << "Failed to initialize GLAD" << std::endl;
        return -1;
    }

    glfwSetCursorPosCallback(window, mouse_callback);
    glfwSetScrollCallback(window, scroll_callback);

    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

    float currentFrame = glfwGetTime();
    deltaTime = currentFrame - lastFrame;
    lastFrame = currentFrame;

    glEnable(GL_DEPTH_TEST);

    Shader shader("shaders/vertex.glsl", "shaders/fragment.glsl");

    float vertices[] = 
    {
        // front face (red)
        -0.5f, -0.5f, -0.5f,  0.90f, 0.20f, 0.20f,
         0.5f, -0.5f, -0.5f,  0.90f, 0.20f, 0.20f,
         0.5f,  0.5f, -0.5f,  0.90f, 0.20f, 0.20f,
         0.5f,  0.5f, -0.5f,  0.90f, 0.20f, 0.20f,
        -0.5f,  0.5f, -0.5f,  0.90f, 0.20f, 0.20f,
        -0.5f, -0.5f, -0.5f,  0.90f, 0.20f, 0.20f,

        // back face (green)
        -0.5f, -0.5f,  0.5f,  0.20f, 0.80f, 0.20f,
         0.5f, -0.5f,  0.5f,  0.20f, 0.80f, 0.20f,
         0.5f,  0.5f,  0.5f,  0.20f, 0.80f, 0.20f,
         0.5f,  0.5f,  0.5f,  0.20f, 0.80f, 0.20f,
        -0.5f,  0.5f,  0.5f,  0.20f, 0.80f, 0.20f,
        -0.5f, -0.5f,  0.5f,  0.20f, 0.80f, 0.20f,

        // left face (blue)
        -0.5f,  0.5f,  0.5f,  0.20f, 0.30f, 0.90f,
        -0.5f,  0.5f, -0.5f,  0.20f, 0.30f, 0.90f,
        -0.5f, -0.5f, -0.5f,  0.20f, 0.30f, 0.90f,
        -0.5f, -0.5f, -0.5f,  0.20f, 0.30f, 0.90f,
        -0.5f, -0.5f,  0.5f,  0.20f, 0.30f, 0.90f,
        -0.5f,  0.5f,  0.5f,  0.20f, 0.30f, 0.90f,

        // right face (yellow)
         0.5f,  0.5f,  0.5f,  0.90f, 0.80f, 0.20f,
         0.5f,  0.5f, -0.5f,  0.90f, 0.80f, 0.20f,
         0.5f, -0.5f, -0.5f,  0.90f, 0.80f, 0.20f,
         0.5f, -0.5f, -0.5f,  0.90f, 0.80f, 0.20f,
         0.5f, -0.5f,  0.5f,  0.90f, 0.80f, 0.20f,
         0.5f,  0.5f,  0.5f,  0.90f, 0.80f, 0.20f,

        // bottom face (purple)
        -0.5f, -0.5f, -0.5f,  0.70f, 0.30f, 0.90f,
         0.5f, -0.5f, -0.5f,  0.70f, 0.30f, 0.90f,
         0.5f, -0.5f,  0.5f,  0.70f, 0.30f, 0.90f,
         0.5f, -0.5f,  0.5f,  0.70f, 0.30f, 0.90f,
        -0.5f, -0.5f,  0.5f,  0.70f, 0.30f, 0.90f,
        -0.5f, -0.5f, -0.5f,  0.70f, 0.30f, 0.90f,

        // top face (cyan)
        -0.5f,  0.5f, -0.5f,  0.20f, 0.80f, 0.85f,
         0.5f,  0.5f, -0.5f,  0.20f, 0.80f, 0.85f,
         0.5f,  0.5f,  0.5f,  0.20f, 0.80f, 0.85f,
         0.5f,  0.5f,  0.5f,  0.20f, 0.80f, 0.85f,
        -0.5f,  0.5f,  0.5f,  0.20f, 0.80f, 0.85f,
        -0.5f,  0.5f, -0.5f,  0.20f, 0.80f, 0.85f
    };

    glm::vec3 cubePositions[] = 
    {
        glm::vec3( 0.0f,  0.0f,  0.0f), 
        glm::vec3( 2.0f,  5.0f, -15.0f), 
        glm::vec3(-1.5f, -2.2f, -2.5f),  
        glm::vec3(-3.8f, -2.0f, -12.3f),  
        glm::vec3( 2.4f, -0.4f, -3.5f),  
        glm::vec3(-1.7f,  3.0f, -7.5f),  
        glm::vec3( 1.3f, -2.0f, -2.5f),  
        glm::vec3( 1.5f,  2.0f, -2.5f), 
        glm::vec3( 1.5f,  0.2f, -1.5f), 
        glm::vec3(-1.3f,  1.0f, -1.5f)  
    };

    unsigned int VBO, VAO;
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    glBindVertexArray(VAO);

    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);

    /* MAIN LOOP */
    while(!glfwWindowShouldClose(window)) 
    {
        float currentFrame = static_cast<float>(glfwGetTime());
        deltaTime = currentFrame - lastFrame;
        lastFrame = currentFrame;

        process_input(window);

        /* RENDERING */
        glClearColor(BG_COLOR.r, BG_COLOR.g, BG_COLOR.b, BG_COLOR.a);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        shader.use();

        glBindVertexArray(VAO);

        glm::mat4 view = camera.GetViewMatrix();
        glm::mat4 projection = glm::perspective(glm::radians(45.0f), static_cast<float>(SCR_WIDTH) / static_cast<float>(SCR_HEIGHT), 0.1f, 100.0f);

        shader.setMat4("projection", projection);
        shader.setMat4("view", view);

        for (unsigned int i = 0; i < 10; i++) 
        {
            glm::mat4 model = glm::mat4(1.0f);
            model = glm::translate(model, cubePositions[i]);
            float angle = 20 * i;
            model = glm::rotate(model, glm::radians(angle), glm::vec3(0.5f, 1.0f, 0.0f));  

            shader.setMat4("model", model);
            glDrawArrays(GL_TRIANGLES, 0, 36);
        }

        /* Swap buffers and handle events */
        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);

    glfwTerminate();
    return 0;
}


void framebuffer_size_callback(GLFWwindow *window, int width, int height) 
{
    glViewport(0, 0, width, height);
}

void mouse_callback(GLFWwindow* window, double xposIn, double yposIn) 
{
    float xpos = static_cast<float>(xposIn);
    float ypos = static_cast<float>(yposIn);

    if (firstMouse) 
    {
        lastX = xpos;
        lastY = ypos;
        firstMouse = false;
    }

    float xoffset = xpos - lastX;
    float yoffset = lastY - ypos; // reversed since y-coordinates go from bottom to top

    lastX = xpos;
    lastY = ypos;

    camera.ProcessMouseMovement(xoffset, yoffset);
}

void scroll_callback(GLFWwindow* window, double xoffset, double yoffset) 
{
    camera.ProcessMouseScroll(static_cast<float>(yoffset));
}

void process_input(GLFWwindow *window) 
{
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);

    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
        camera.ProcessKeyboard(FORWARD, deltaTime);
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
        camera.ProcessKeyboard(BACKWARD, deltaTime);
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
        camera.ProcessKeyboard(LEFT, deltaTime);
    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
        camera.ProcessKeyboard(RIGHT, deltaTime);
    if (glfwGetKey(window, GLFW_KEY_Q) == GLFW_PRESS || glfwGetKey(window, GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS || glfwGetKey(window, GLFW_KEY_LEFT_CONTROL) == GLFW_PRESS)
        camera.ProcessKeyboard(DOWN, deltaTime);
    if (glfwGetKey(window, GLFW_KEY_E) == GLFW_PRESS || glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS)
        camera.ProcessKeyboard(UP, deltaTime);
}