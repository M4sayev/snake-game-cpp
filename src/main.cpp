#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>

#include <glad/glad.h>
#include <GLFW/glfw3.h>

using namespace std;

struct Point {
    int x, y;
};

const int GRID_SIZE = 20;

vector<Point> snake = {{10, 10}};
Point food = {5, 5};

enum Direction { UP, DOWN, LEFT, RIGHT };
Direction dir = RIGHT;

float lastTime = 0.0f;
float delay = 0.15f;

void framebuffer_size_callback(GLFWwindow* window, int width, int height)
{
    glViewport(0, 0, width, height);
}

void processInput(GLFWwindow* window)
{
    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS && dir != DOWN) dir = UP;
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS && dir != UP) dir = DOWN;
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS && dir != RIGHT) dir = LEFT;
    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS && dir != LEFT) dir = RIGHT;
}

void updateGame()
{
    float currentTime = glfwGetTime();

    if (currentTime - lastTime > delay)
    {
        lastTime = currentTime;

        Point head = snake.front();

        if (dir == UP) head.y++;
        if (dir == DOWN) head.y--;
        if (dir == LEFT) head.x--;
        if (dir == RIGHT) head.x++;

        // Wall collision
        if (head.x < 0 || head.x >= GRID_SIZE || head.y < 0 || head.y >= GRID_SIZE)
        {
            cout << "Game Over!" << endl;
            exit(0);
        }

        // Self collision
        for (auto& s : snake)
        {
            if (head.x == s.x && head.y == s.y)
            {
                cout << "Game Over!" << endl;
                exit(0);
            }
        }

        snake.insert(snake.begin(), head);

        // Food collision
        if (head.x == food.x && head.y == food.y)
        {
            food = { rand() % GRID_SIZE, rand() % GRID_SIZE };
        }
        else
        {
            snake.pop_back();
        }
    }
}

void drawSquare(int x, int y)
{
    float fx = (float)x / GRID_SIZE * 2 - 1;
    float fy = (float)y / GRID_SIZE * 2 - 1;
    float size = 2.0f / GRID_SIZE;

    glVertex2f(fx, fy);
    glVertex2f(fx + size, fy);
    glVertex2f(fx + size, fy + size);
    glVertex2f(fx, fy + size);
}

void render()
{
    glClear(GL_COLOR_BUFFER_BIT);

    // Draw snake
    glColor3f(0.0f, 1.0f, 0.0f);
    glBegin(GL_QUADS);
    for (auto& s : snake)
        drawSquare(s.x, s.y);
    glEnd();

    // Draw food
    glColor3f(1.0f, 0.0f, 0.0f);
    glBegin(GL_QUADS);
    drawSquare(food.x, food.y);
    glEnd();
}

int main()
{
    srand(time(0));

    if (!glfwInit())
    {
        cout << "Failed to initialize GLFW" << endl;
        return -1;
    }

    glfwWindowHint(GLFW_SAMPLES, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);

    // IMPORTANT: use compatibility profile for glBegin
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_COMPAT_PROFILE);

    GLFWwindow* window = glfwCreateWindow(800, 600, "Snake Game", NULL, NULL);
    if (window == NULL)
    {
        cout << "Failed to open GLFW window" << endl;
        return -1;
    }

    glfwMakeContextCurrent(window);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    {
        cout << "Failed to initialize GLAD" << endl;
        return -1;
    }

    glViewport(0, 0, 800, 600);
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

    while (!glfwWindowShouldClose(window))
    {
        processInput(window);
        updateGame();
        render();

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwTerminate();
    return 0;
}