#include "snake.h"

Snake::Snake(GridPos startPos, Color snakeColor) {
    body.push_back(startPos);
    direction = {1, 0}; // Start moving right
    color = snakeColor;
    score = 0;
    alive = true;
}

void Snake::Move(bool grow) {
    GridPos newHead = {body.front().x + direction.x, body.front().y + direction.y};
    
    // Wrapped field
    if (newHead.x < 0) newHead.x = GRID_WIDTH - 1;
    if (newHead.x >= GRID_WIDTH) newHead.x = 0;
    if (newHead.y < 0) newHead.y = GRID_HEIGHT - 1;
    if (newHead.y >= GRID_HEIGHT) newHead.y = 0;
    
    body.push_front(newHead);
    
    if (!grow) {
        body.pop_back();
    }
}

void Snake::ChangeDirection(GridPos newDirection) {
    // Prevent snake from turning 180 degrees
    if (newDirection.x != -direction.x || newDirection.y != -direction.y) {
        direction = newDirection;
    }
}

bool Snake::CheckSelfCollision() const {
    GridPos head = body.front();
    for (size_t i = 1; i < body.size(); i++) {
        if (head.x == body[i].x && head.y == body[i].y) {
            return true;
        }
    }
    return false;
}

bool Snake::CheckObstacleCollision(const std::vector<GridPos>& obstacles) const {
    GridPos head = body.front();
    for (const auto& obstacle : obstacles) {
        if (head.x == obstacle.x && head.y == obstacle.y) {
            return true;
        }
    }
    return false;
}

bool Snake::CheckSnakeCollision(const Snake& otherSnake) const {
    GridPos head = body.front();
    for (const auto& segment : otherSnake.body) {
        if (head.x == segment.x && head.y == segment.y) {
            return true;
        }
    }
    return false;
}

void Snake::Draw() const {
    for (size_t i = 0; i < body.size(); i++) {
        Color segmentColor = color;
        
        // Head is darker
        if (i == 0) {
            segmentColor = ColorBrightness(color, -0.3f);
        }
        // Tail is lighter
        else if (i == body.size() - 1) {
            segmentColor = ColorBrightness(color, 0.2f);
        }
        
        DrawRectangle(body[i].x * CELL_SIZE, body[i].y * CELL_SIZE + 50, CELL_SIZE, CELL_SIZE, segmentColor);
        DrawRectangleLines(body[i].x * CELL_SIZE, body[i].y * CELL_SIZE + 50, CELL_SIZE, CELL_SIZE, ColorBrightness(segmentColor, -0.2f));
        
    }
}