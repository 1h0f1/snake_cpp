#pragma once
#include "common.h"

struct Level {
    std::string name;
    std::vector<GridPos> obstacles;
    
    Level(const std::string& levelName = "");
    
    bool SaveToFile(const std::string& filename);
    bool LoadFromFile(const std::string& filename);
    void Clear();
    void AddObstacle(GridPos pos);
    void RemoveObstacle(GridPos pos);
};