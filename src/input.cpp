#include "input.h"

void processInput(GLFWwindow* window, GameState& state)
{
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);

    // WASD + arrow keys
    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS ||
        glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS)
        state.setDirection(Direction::UP);

    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS ||
        glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS)
        state.setDirection(Direction::DOWN);

    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS ||
        glfwGetKey(window, GLFW_KEY_LEFT) == GLFW_PRESS)
        state.setDirection(Direction::LEFT);

    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS ||
        glfwGetKey(window, GLFW_KEY_RIGHT) == GLFW_PRESS)
        state.setDirection(Direction::RIGHT);

    // R to restart after game over
    if (state.status == GameStatus::GAME_OVER &&
        glfwGetKey(window, GLFW_KEY_R) == GLFW_PRESS)
        state.reset();
}