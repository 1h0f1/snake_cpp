#pragma once

#include "raylib.h"
#include <vector>
#include <deque>
#include <algorithm>
#include <fstream>
#include <string>
#include <iostream>
#include <cstdlib>
#include <ctime>

// Game constants
const int CELL_SIZE = 25;
const int GRID_WIDTH = 24;
const int GRID_HEIGHT = 18;
const int SCREEN_WIDTH = CELL_SIZE * GRID_WIDTH;
const int SCREEN_HEIGHT = CELL_SIZE * GRID_HEIGHT + 50; // +50 for score panel
const int MAX_LEVELS = 5;
const Color SNAKE1_COLOR = DARKGREEN;
const Color SNAKE2_COLOR = DARKBLUE;
const Color FOOD_COLOR = RED;
const Color OBSTACLE_COLOR = GRAY;
const Color BACKGROUND_COLOR = RAYWHITE;
const Color UI_COLOR = DARKGRAY;

// Structure for grid position
struct GridPos {
    int x, y;
    
    bool operator==(const GridPos& other) const {
        return x == other.x && y == other.y;
    }
    
    bool operator!=(const GridPos& other) const {
        return !(*this == other);
    }
};