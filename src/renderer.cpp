#include "renderer.h"

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <iostream>
#include <cmath>  

static void drawSquare(int x, int y)
{
    float fx   = static_cast<float>(x) / GRID_SIZE * 2.0f - 1.0f;
    float fy   = static_cast<float>(y) / GRID_SIZE * 2.0f - 1.0f;
    float size = 2.0f / GRID_SIZE;
    float pad  = size * 0.05f;  // tiny gap for space

    glVertex2f(fx + pad,        fy + pad);
    glVertex2f(fx + size - pad, fy + pad);
    glVertex2f(fx + size - pad, fy + size - pad);
    glVertex2f(fx + pad,        fy + size - pad);
}

void render(const GameState& state)
{
    glClearColor(0.05f, 0.05f, 0.05f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);

    if (state.status == GameStatus::GAME_OVER) {
        float t = static_cast<float>(glfwGetTime());
        float pulse = 0.5f + 0.5f * std::sin(t * 6.0f);
        glClearColor(0.3f * pulse, 0.0f, 0.0f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);
    }

    glBegin(GL_QUADS);
    bool isHead = true;
    for (const auto& s : state.snake) {
        if (isHead) {
            glColor3f(0.4f, 1.0f, 0.4f);   
            isHead = false;
        } else {
            glColor3f(0.1f, 0.75f, 0.1f); 
        }
        drawSquare(s.x, s.y);
    }
    glEnd();

    glColor3f(1.0f, 0.25f, 0.25f);
    glBegin(GL_QUADS);
    drawSquare(state.food.x, state.food.y);
    glEnd();

    static int lastScore = -1;
    if (state.score != lastScore) {
        lastScore = state.score;
        std::cout << "Score: " << state.score << "\n";
    }
}