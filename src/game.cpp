#include "game.h"

#include <cstdlib>
#include <ctime>
#include <algorithm>

GameState::GameState()
{
    std::srand(static_cast<unsigned>(std::time(nullptr)));
    reset();
}

void GameState::reset()
{
    snake    = { {GRID_SIZE / 2, GRID_SIZE / 2} };
    dir      = Direction::RIGHT;
    status   = GameStatus::RUNNING;
    score    = 0;
    lastTime = 0.0f;
    delay    = 0.15f;
    spawnFood();
}

void GameState::setDirection(Direction newDir)
{
    // Prevent 180-degree reversal
    if (newDir == Direction::UP    && dir == Direction::DOWN)  return;
    if (newDir == Direction::DOWN  && dir == Direction::UP)    return;
    if (newDir == Direction::LEFT  && dir == Direction::RIGHT) return;
    if (newDir == Direction::RIGHT && dir == Direction::LEFT)  return;
    dir = newDir;
}

void GameState::update(float currentTime)
{
    if (status != GameStatus::RUNNING) return;
    if (currentTime - lastTime < delay) return;

    lastTime = currentTime;

    Point head = snake.front();

    switch (dir) {
        case Direction::UP:    head.y++; break;
        case Direction::DOWN:  head.y--; break;
        case Direction::LEFT:  head.x--; break;
        case Direction::RIGHT: head.x++; break;
    }

    // Wall collision
    if (head.x < 0 || head.x >= GRID_SIZE ||
        head.y < 0 || head.y >= GRID_SIZE)
    {
        status = GameStatus::GAME_OVER;
        return;
    }

    // Self collision
    if (isOccupied(head)) {
        status = GameStatus::GAME_OVER;
        return;
    }

    snake.insert(snake.begin(), head);

    if (head == food) {
        score++;
        // Gradually speed up, capped at 0.05s
        delay = std::max(0.05f, delay - 0.002f);
        spawnFood();
    } else {
        snake.pop_back();
    }
}

// --- private ---

bool GameState::isOccupied(const Point& p) const
{
    for (const auto& s : snake)
        if (s == p) return true;
    return false;
}

void GameState::spawnFood()
{
    // Collect all free cells, pick one at random
    std::vector<Point> free;
    free.reserve(GRID_SIZE * GRID_SIZE - static_cast<int>(snake.size()));

    for (int x = 0; x < GRID_SIZE; x++)
        for (int y = 0; y < GRID_SIZE; y++) {
            Point p{x, y};
            if (!isOccupied(p))
                free.push_back(p);
        }

    if (free.empty()) return; // Snake fills the board — you win!
    food = free[std::rand() % free.size()];
}