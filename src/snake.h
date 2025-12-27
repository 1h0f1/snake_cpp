#pragma once
#include "common.h"

struct Snake {
    std::deque<GridPos> body;
    GridPos direction;
    Color color;
    int score;
    bool alive;
    
    Snake(GridPos startPos, Color snakeColor);
    
    void Move(bool grow = false);
    void ChangeDirection(GridPos newDirection);
    bool CheckSelfCollision() const;
    bool CheckObstacleCollision(const std::vector<GridPos>& obstacles) const;
    bool CheckSnakeCollision(const Snake& otherSnake) const;
    void Draw() const;
};