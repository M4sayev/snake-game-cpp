#pragma once
#include <vector>

const int GRID_SIZE = 20;

enum class Direction { UP, DOWN, LEFT, RIGHT };

enum class GameStatus { RUNNING, GAME_OVER };

struct Point {
    int x, y;
    bool operator==(const Point& other) const {
        return x == other.x && y == other.y;
    }
};

struct GameState {
    std::vector<Point> snake;
    Point              food;
    Direction          dir;
    GameStatus         status;
    int                score;
    float              lastTime;
    float              delay;

    GameState();

    void reset();
    void update(float currentTime);
    void setDirection(Direction newDir);

private:
    void spawnFood();
    bool isOccupied(const Point& p) const;
};