#include "game.h"
#include <raylib.h>

SnakeGame::SnakeGame() : 
    currentState(MAIN_MENU),
    snake1({GRID_WIDTH/4, GRID_HEIGHT/2}, SNAKE1_COLOR),
    snake2({3*GRID_WIDTH/4, GRID_HEIGHT/2}, SNAKE2_COLOR),
    twoPlayers(false),
    gameSpeed(10),
    framesSinceLastMove(0),
    placingObstacles(true),
    currentLevel(0) {
    
    std::srand(std::time(NULL));
    GenerateFood();
    LoadLevels();
}

void SnakeGame::LoadLevels() {
    levels.clear();
    
    Level emptyLevel("Empty Field");
    levels.push_back(emptyLevel);
    
    Level borderLevel("Border");
    for (int x = 0; x < GRID_WIDTH; x++) {
        borderLevel.AddObstacle({x, 0});
        borderLevel.AddObstacle({x, GRID_HEIGHT-1});
    }
    for (int y = 0; y < GRID_HEIGHT; y++) {
        borderLevel.AddObstacle({0, y});
        borderLevel.AddObstacle({GRID_WIDTH-1, y});
    }
    levels.push_back(borderLevel);
    
    Level obstaclesLevel("Obstacles");
    for (int i = 0; i < 15; i++) {
        int x = std::rand() % GRID_WIDTH;
        int y = std::rand() % GRID_HEIGHT;
        if (!(x >= GRID_WIDTH/2 - 2 && x <= GRID_WIDTH/2 + 2 && 
              y >= GRID_HEIGHT/2 - 2 && y <= GRID_HEIGHT/2 + 2)) {
            obstaclesLevel.AddObstacle({x, y});
        }
    }
    levels.push_back(obstaclesLevel);
    
    for (int i = 1; i <= MAX_LEVELS; i++) {
        Level customLevel;
        if (customLevel.LoadFromFile("level" + std::to_string(i) + ".txt")) {
            levels.push_back(customLevel);
        }
    }
}

void SnakeGame::GenerateFood() {
    while (true) {
        food.x = std::rand() % GRID_WIDTH;
        food.y = std::rand() % GRID_HEIGHT;
        
        bool valid = true;
        
        for (const auto& segment : snake1.body) {
            if (food.x == segment.x && food.y == segment.y) {
                valid = false;
                break;
            }
        }
        
        if (twoPlayers && valid) {
            for (const auto& segment : snake2.body) {
                if (food.x == segment.x && food.y == segment.y) {
                    valid = false;
                    break;
                }
            }
        }
        
        if (valid) {
            for (const auto& obstacle : obstacles) {
                if (food.x == obstacle.x && food.y == obstacle.y) {
                    valid = false;
                    break;
                }
            }
        }
        
        if (valid) break;
    }
}

void SnakeGame::ResetGame() {
    snake1 = Snake({GRID_WIDTH/4, GRID_HEIGHT/2}, SNAKE1_COLOR);
    snake2 = Snake({3*GRID_WIDTH/4, GRID_HEIGHT/2}, SNAKE2_COLOR);
    gameSpeed = 10;
    framesSinceLastMove = 0;
    GenerateFood();
}

void SnakeGame::Update() {
    switch (currentState) {
        case MAIN_MENU: UpdateMainMenu(); break;
        case PLAYING: UpdateGame(); break;
        case LEVEL_EDITOR: UpdateLevelEditor(); break;
        case LEVEL_SELECT: UpdateLevelSelect(); break;
        case GAME_OVER: UpdateGameOver(); break;
    }
}

void SnakeGame::Draw() {
    BeginDrawing();
    ClearBackground(BACKGROUND_COLOR);
    
    DrawRectangle(0, 0, SCREEN_WIDTH, 50, UI_COLOR);
    
    switch (currentState) {
        case MAIN_MENU: DrawMainMenu(); break;
        case PLAYING: DrawGame(); break;
        case LEVEL_EDITOR: DrawLevelEditor(); break;
        case LEVEL_SELECT: DrawLevelSelect(); break;
        case GAME_OVER: DrawGameOver(); break;
    }
    
    DrawText(TextFormat("FPS: %d", GetFPS()), 10, SCREEN_HEIGHT - 20, 10, DARKGRAY);
    EndDrawing();
}

void SnakeGame::UpdateMainMenu() {
    if (IsKeyPressed(KEY_ONE) || IsKeyPressed(KEY_KP_1)) {
        twoPlayers = false;
        currentState = LEVEL_SELECT;
    }
    if (IsKeyPressed(KEY_TWO) || IsKeyPressed(KEY_KP_2)) {
        twoPlayers = true;
        currentState = LEVEL_SELECT;
    }
    if (IsKeyPressed(KEY_E)) {
        currentState = LEVEL_EDITOR;
        editorLevel.Clear();
    }
    if (IsKeyPressed(KEY_ESCAPE)) {
        CloseWindow();
    }
}

void SnakeGame::DrawMainMenu() {
    DrawText("SNAKE GAME", SCREEN_WIDTH/2 - MeasureText("SNAKE GAME", 50)/2, 80, 50, DARKGREEN);
    
    DrawText("1 - Single Player", SCREEN_WIDTH/2 - MeasureText("1 - Single Player", 30)/2, 180, 30, DARKBLUE);
    DrawText("2 - Two Players", SCREEN_WIDTH/2 - MeasureText("2 - Two Players", 30)/2, 230, 30, DARKBLUE);
    DrawText("E - Level Editor", SCREEN_WIDTH/2 - MeasureText("E - Level Editor", 30)/2, 280, 30, DARKBLUE);
    DrawText("ESC - Exit", SCREEN_WIDTH/2 - MeasureText("ESC - Exit", 30)/2, 330, 30, DARKBLUE);
    
    DrawText("Controls for Player 1: WASD", SCREEN_WIDTH/2 - MeasureText("Controls for Player 1: WASD", 20)/2, 400, 20, DARKGRAY);
    DrawText("Controls for Player 2: Arrow Keys", SCREEN_WIDTH/2 - MeasureText("Controls for Player 2: Arrow Keys", 20)/2, 430, 20, DARKGRAY);
    
    DrawRectangle(SCREEN_WIDTH/2 - 100, 500, 20, 20, SNAKE1_COLOR);
    DrawRectangle(SCREEN_WIDTH/2 - 70, 500, 20, 20, ColorBrightness(SNAKE1_COLOR, -0.3f));
    DrawText("Snake 1", SCREEN_WIDTH/2 - 120, 530, 20, SNAKE1_COLOR);
    
    DrawRectangle(SCREEN_WIDTH/2 + 50, 500, 20, 20, SNAKE2_COLOR);
    DrawRectangle(SCREEN_WIDTH/2 + 80, 500, 20, 20, ColorBrightness(SNAKE2_COLOR, -0.3f));
    DrawText("Snake 2", SCREEN_WIDTH/2 + 30, 530, 20, SNAKE2_COLOR);
}

void SnakeGame::UpdateLevelSelect() {
    if (IsKeyPressed(KEY_DOWN)) {
        currentLevel = (currentLevel + 1) % levels.size();
    }
    if (IsKeyPressed(KEY_UP)) {
        currentLevel = (currentLevel - 1 + levels.size()) % levels.size();
    }
    if (IsKeyPressed(KEY_ENTER)) {
        obstacles = levels[currentLevel].obstacles;
        ResetGame();
        currentState = PLAYING;
    }
    if (IsKeyPressed(KEY_M)) {
        currentState = MAIN_MENU;
    }
}

void SnakeGame::DrawLevelSelect() {
    DrawText("LEVEL SELECTION", SCREEN_WIDTH/2 - MeasureText("LEVEL SELECTION", 40)/2, 80, 40, DARKGREEN);
    
    for (size_t i = 0; i < levels.size(); i++) {
        Color color = (static_cast<int>(i) == currentLevel) ? RED : DARKGRAY;
        DrawText(levels[i].name.c_str(), 
                SCREEN_WIDTH/2 - MeasureText(levels[i].name.c_str(), 30)/2, 
                180 + i * 40, 30, color);
    }
    
    DrawText("UP/DOWN ARROWS - select level", SCREEN_WIDTH/2 - MeasureText("UP/DOWN ARROWS - select level", 20)/2, 450, 20, DARKGRAY);
    DrawText("ENTER - start game", SCREEN_WIDTH/2 - MeasureText("ENTER - start game", 20)/2, 480, 20, DARKGRAY);
    DrawText("M - back to menu", SCREEN_WIDTH/2 - MeasureText("M - back to menu", 20)/2, 510, 20, DARKGRAY);
}

void SnakeGame::UpdateGame() {
    if (IsKeyPressed(KEY_W)) snake1.ChangeDirection({0, -1});
    if (IsKeyPressed(KEY_S)) snake1.ChangeDirection({0, 1});
    if (IsKeyPressed(KEY_A)) snake1.ChangeDirection({-1, 0});
    if (IsKeyPressed(KEY_D)) snake1.ChangeDirection({1, 0});
    
    if (twoPlayers) {
        if (IsKeyPressed(KEY_UP)) snake2.ChangeDirection({0, -1});
        if (IsKeyPressed(KEY_DOWN)) snake2.ChangeDirection({0, 1});
        if (IsKeyPressed(KEY_LEFT)) snake2.ChangeDirection({-1, 0});
        if (IsKeyPressed(KEY_RIGHT)) snake2.ChangeDirection({1, 0});
    }
    
    if (IsKeyPressed(KEY_M)) {
        currentState = MAIN_MENU;
        return;
    }
    
    framesSinceLastMove++;
    if (framesSinceLastMove >= 60 / gameSpeed) {
        framesSinceLastMove = 0;
        
        if (snake1.alive) {
            snake1.Move();
            
            if (snake1.CheckSelfCollision() || snake1.CheckObstacleCollision(obstacles) ||
                (twoPlayers && snake1.CheckSnakeCollision(snake2))) {
                snake1.alive = false;
            }
            
            if (snake1.body.front().x == food.x && snake1.body.front().y == food.y) {
                snake1.score += 10;
                snake1.Move(true);
                GenerateFood();
            }
        }
        
        if (twoPlayers && snake2.alive) {
            snake2.Move();
            
            if (snake2.CheckSelfCollision() || snake2.CheckObstacleCollision(obstacles) || 
                snake2.CheckSnakeCollision(snake1)) {
                snake2.alive = false;
            }
            
            if (snake2.body.front().x == food.x && snake2.body.front().y == food.y) {
                snake2.score += 10;
                snake2.Move(true);
                GenerateFood();
            }
        }
        
        if (!snake1.alive || (twoPlayers && !snake2.alive)) {
            currentState = GAME_OVER;
        }
    }
}

void SnakeGame::DrawGame() {
    for (int y = 0; y < GRID_HEIGHT; y++) {
        for (int x = 0; x < GRID_WIDTH; x++) {
            Color cellColor = ((x + y) % 2 == 0) ? LIGHTGRAY : ColorBrightness(LIGHTGRAY, 0.05f);
            DrawRectangle(x * CELL_SIZE, y * CELL_SIZE + 50, CELL_SIZE, CELL_SIZE, cellColor);
        }
    }
    
    for (const auto& obstacle : obstacles) {
        DrawRectangle(obstacle.x * CELL_SIZE, obstacle.y * CELL_SIZE + 50, CELL_SIZE, CELL_SIZE, OBSTACLE_COLOR);
        DrawRectangleLines(obstacle.x * CELL_SIZE, obstacle.y * CELL_SIZE + 50, CELL_SIZE, CELL_SIZE, ColorBrightness(OBSTACLE_COLOR, -0.3f));
    }
    
    DrawRectangle(food.x * CELL_SIZE, food.y * CELL_SIZE + 50, CELL_SIZE, CELL_SIZE, FOOD_COLOR);
    DrawCircle(food.x * CELL_SIZE + CELL_SIZE/2.0f, food.y * CELL_SIZE + CELL_SIZE/2.0f + 50, CELL_SIZE/3.0f, ColorBrightness(FOOD_COLOR, 0.3f));
    
    snake1.Draw();
    if (twoPlayers) {
        snake2.Draw();
    }
    
    DrawText(TextFormat("Score 1: %d", snake1.score), 20, 15, 20, SNAKE1_COLOR);
    if (twoPlayers) {
        DrawText(TextFormat("Score 2: %d", snake2.score), SCREEN_WIDTH - 150, 15, 20, SNAKE2_COLOR);
    }
    DrawText(TextFormat("Speed: %d", gameSpeed), SCREEN_WIDTH/2 - 50, 15, 20, DARKGRAY);
    
    if (!snake1.alive) {
        DrawText("PLAYER 1 LOST", SCREEN_WIDTH/2 - MeasureText("PLAYER 1 LOST", 30)/2, SCREEN_HEIGHT/2 - 50, 30, RED);
    }
    if (twoPlayers && !snake2.alive) {
        DrawText("PLAYER 2 LOST", SCREEN_WIDTH/2 - MeasureText("PLAYER 2 LOST", 30)/2, SCREEN_HEIGHT/2, 30, RED);
    }
    
    DrawText("M - menu", 10, SCREEN_HEIGHT - 40, 15, DARKGRAY);
}

void SnakeGame::UpdateLevelEditor() {
    Vector2 mousePos = GetMousePosition();
    GridPos gridPos = {
        static_cast<int>(mousePos.x / CELL_SIZE), 
        static_cast<int>((mousePos.y - 50) / CELL_SIZE)
    };
    
    if (gridPos.x >= 0 && gridPos.x < GRID_WIDTH && 
        gridPos.y >= 0 && gridPos.y < GRID_HEIGHT) {
        
        if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
            if (placingObstacles) {
                editorLevel.AddObstacle(gridPos);
            } else {
                editorLevel.RemoveObstacle(gridPos);
            }
        }
        
        if (IsMouseButtonDown(MOUSE_LEFT_BUTTON) && placingObstacles) {
            editorLevel.AddObstacle(gridPos);
        }
        if (IsMouseButtonDown(MOUSE_RIGHT_BUTTON)) {
            editorLevel.RemoveObstacle(gridPos);
        }
    }
    
    if (IsKeyPressed(KEY_SPACE)) {
        placingObstacles = !placingObstacles;
    }
    if (IsKeyPressed(KEY_C)) {
        editorLevel.Clear();
    }
    if (IsKeyPressed(KEY_S)) {
        static int saveSlot = 1;
        editorLevel.SaveToFile("level" + std::to_string(saveSlot) + ".txt");
        LoadLevels();
        saveSlot = (saveSlot % MAX_LEVELS) + 1;
    }
    if (IsKeyPressed(KEY_L)) {
        static int loadSlot = 1;
        editorLevel.LoadFromFile("level" + std::to_string(loadSlot) + ".txt");
        loadSlot = (loadSlot % MAX_LEVELS) + 1;
    }
    if (IsKeyPressed(KEY_M)) {
        currentState = MAIN_MENU;
    }
}

void SnakeGame::DrawLevelEditor() {
    for (int y = 0; y < GRID_HEIGHT; y++) {
        for (int x = 0; x < GRID_WIDTH; x++) {
            Color cellColor = ((x + y) % 2 == 0) ? LIGHTGRAY : ColorBrightness(LIGHTGRAY, 0.05f);
            DrawRectangle(x * CELL_SIZE, y * CELL_SIZE + 50, CELL_SIZE, CELL_SIZE, cellColor);
        }
    }
    
    for (const auto& obstacle : editorLevel.obstacles) {
        DrawRectangle(obstacle.x * CELL_SIZE, obstacle.y * CELL_SIZE + 50, CELL_SIZE, CELL_SIZE, OBSTACLE_COLOR);
        DrawRectangleLines(obstacle.x * CELL_SIZE, obstacle.y * CELL_SIZE + 50, CELL_SIZE, CELL_SIZE, ColorBrightness(OBSTACLE_COLOR, -0.3f));
    }
    
    DrawText("LEVEL EDITOR", SCREEN_WIDTH/2 - MeasureText("LEVEL EDITOR", 30)/2, 15, 30, DARKBLUE);
    DrawText(TextFormat("Mode: %s", placingObstacles ? "PLACEMENT" : "REMOVAL"), 
            SCREEN_WIDTH - 200, 70, 20, placingObstacles ? RED : BLUE);
    
    DrawText("LMB - place/remove obstacle", 10, 70, 20, DARKGRAY);
    DrawText("RMB - remove obstacle", 10, 100, 20, DARKGRAY);
    DrawText("SPACE - toggle mode", 10, 130, 20, DARKGRAY);
    DrawText("C - clear level", 10, 160, 20, DARKGRAY);
    DrawText("S - save level", 10, 190, 20, DARKGRAY);
    DrawText("L - load level", 10, 220, 20, DARKGRAY);
    DrawText("M - back to menu", 10, 250, 20, DARKGRAY);
    
    DrawText(TextFormat("Name: %s", editorLevel.name.c_str()), 
            SCREEN_WIDTH/2 - MeasureText(TextFormat("Name: %s", editorLevel.name.c_str()), 20)/2, 
            SCREEN_HEIGHT - 80, 20, DARKGREEN);
    DrawText(TextFormat("Obstacles: %d", (int)editorLevel.obstacles.size()), 
            SCREEN_WIDTH/2 - MeasureText(TextFormat("Obstacles: %d", (int)editorLevel.obstacles.size()), 20)/2, 
            SCREEN_HEIGHT - 50, 20, DARKGREEN);
}

void SnakeGame::UpdateGameOver() {
    if (IsKeyPressed(KEY_ENTER)) {
        ResetGame();
        currentState = PLAYING;
    }
    if (IsKeyPressed(KEY_M)) {
        currentState = MAIN_MENU;
    }
    if (IsKeyPressed(KEY_ESCAPE)) {
        CloseWindow();
    }
}

void SnakeGame::DrawGameOver() {
    DrawText("GAME OVER", SCREEN_WIDTH/2 - MeasureText("GAME OVER", 50)/2, 100, 50, RED);
    
    DrawText(TextFormat("Player 1 Score: %d", snake1.score), 
            SCREEN_WIDTH/2 - MeasureText(TextFormat("Player 1 Score: %d", snake1.score), 30)/2, 
            200, 30, SNAKE1_COLOR);
    
    if (twoPlayers) {
        DrawText(TextFormat("Player 2 Score: %d", snake2.score), 
                SCREEN_WIDTH/2 - MeasureText(TextFormat("Player 2 Score: %d", snake2.score), 30)/2, 
                250, 30, SNAKE2_COLOR);
        
        if (snake1.score > snake2.score) {
            DrawText("PLAYER 1 WINS!", SCREEN_WIDTH/2 - MeasureText("PLAYER 1 WINS!", 40)/2, 320, 40, SNAKE1_COLOR);
        } else if (snake2.score > snake1.score) {
            DrawText("PLAYER 2 WINS!", SCREEN_WIDTH/2 - MeasureText("PLAYER 2 WINS!", 40)/2, 320, 40, SNAKE2_COLOR);
        } else {
            DrawText("DRAW!", SCREEN_WIDTH/2 - MeasureText("DRAW!", 40)/2, 320, 40, DARKPURPLE);
        }
    }
    
    DrawText("ENTER - play again", SCREEN_WIDTH/2 - MeasureText("ENTER - play again", 25)/2, 400, 25, DARKGRAY);
    DrawText("M - main menu", SCREEN_WIDTH/2 - MeasureText("M - main menu", 25)/2, 440, 25, DARKGRAY);
    DrawText("ESC - exit", SCREEN_WIDTH/2 - MeasureText("ESC - exit", 25)/2, 480, 25, DARKGRAY);
}