#include "shader.h"

#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include <iostream>

void framebuffer_size_callback(GLFWwindow *window, int width, int height) {
    glViewport(0, 0, width, height);
}

void process_input(GLFWwindow *window) {
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);
}

const unsigned int SCR_WIDTH = 1200;
const unsigned int SCR_HEIGHT = 800;

const glm::vec4 BG_COLOR(0.35f, 0.7f, 0.7f, 1.0f);

int main() {
    std::cout << "hello world\n" << std::endl;

    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

#ifdef __APPLE__
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
#endif

    GLFWwindow *window = glfwCreateWindow(SCR_WIDTH, SCR_HEIGHT, "LearnOpenGL", NULL, NULL);
    if (window == NULL) {
        std::cout << "Failed to create GLFW window" << std::endl;
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        std::cout << "Failed to initialize GLAD" << std::endl;
        return -1;
    }
    

    /* where the real code goes */

    glEnable(GL_DEPTH_TEST);

    Shader shader("shaders/vertex.glsl", "shaders/fragment.glsl");

    

    float vertices[] = {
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

    glm::vec3 cubePositions[] = {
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
        process_input(window);

        /* RENDERING */
        glClearColor(BG_COLOR.r, BG_COLOR.g, BG_COLOR.b, BG_COLOR.a);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        shader.use();

        glBindVertexArray(VAO);


        glm::mat4 view = glm::mat4(1.0f);
        // note that we're translating the scene in the reverse direction of where we want to move
        view = glm::translate(view, glm::vec3(0.0f, 0.0f, -3.0f)); 

        glm::mat4 projection;
        projection = glm::perspective(glm::radians(45.0f), (float)SCR_WIDTH / (float)SCR_HEIGHT, 0.1f, 100.0f);

        shader.setMat4("projection", projection);
        shader.setMat4("view", view);

        for (unsigned int i = 0; i < 10; i++) {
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
