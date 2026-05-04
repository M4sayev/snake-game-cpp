#include <iostream>

#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include "game.h"
#include "input.h"
#include "renderer.h"

static void framebufferSizeCallback(GLFWwindow* /*window*/, int width, int height)
{
    glViewport(0, 0, width, height);
}

static GLFWwindow* initWindow(int width, int height, const char* title)
{
    if (!glfwInit()) {
        std::cerr << "Failed to initialize GLFW\n";
        return nullptr;
    }

    glfwWindowHint(GLFW_SAMPLES, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_COMPAT_PROFILE);

    GLFWwindow* window = glfwCreateWindow(width, height, title, nullptr, nullptr);
    if (!window) {
        std::cerr << "Failed to create GLFW window\n";
        glfwTerminate();
        return nullptr;
    }

    glfwMakeContextCurrent(window);

    if (!gladLoadGLLoader(reinterpret_cast<GLADloadproc>(glfwGetProcAddress))) {
        std::cerr << "Failed to initialize GLAD\n";
        glfwTerminate();
        return nullptr;
    }

    glViewport(0, 0, width, height);
    glfwSetFramebufferSizeCallback(window, framebufferSizeCallback);

    return window;
}

int main()
{
    GLFWwindow* window = initWindow(600, 600, "Snake");
    if (!window) return -1;

    GameState state;

    while (!glfwWindowShouldClose(window)) {
        glfwPollEvents();
        processInput(window, state);
        state.update(static_cast<float>(glfwGetTime()));
        render(state);
        glfwSwapBuffers(window);
    }

    glfwTerminate();
    return 0;
}