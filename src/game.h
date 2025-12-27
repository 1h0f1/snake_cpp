#pragma once
#include "common.h"
#include "snake.h"
#include "level.h"

class SnakeGame {
private:
    enum GameState { MAIN_MENU, PLAYING, LEVEL_EDITOR, LEVEL_SELECT, GAME_OVER };
    GameState currentState;
    
    Snake snake1;
    Snake snake2;
    GridPos food;
    std::vector<GridPos> obstacles;
    std::vector<Level> levels;
    int currentLevel;
    bool twoPlayers;
    int gameSpeed;
    int framesSinceLastMove;
    
    // Level editor
    Level editorLevel;
    bool placingObstacles;
    
    void LoadLevels();
    void GenerateFood();
    void ResetGame();
    
    void UpdateMainMenu();
    void UpdateLevelSelect();
    void UpdateGame();
    void UpdateLevelEditor();
    void UpdateGameOver();
    
    void DrawMainMenu();
    void DrawLevelSelect();
    void DrawGame();
    void DrawLevelEditor();
    void DrawGameOver();

public:
    SnakeGame();
    void Update();
    void Draw();
};