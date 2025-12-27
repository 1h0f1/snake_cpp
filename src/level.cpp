#include "level.h"

Level::Level(const std::string& levelName) : name(levelName) {}

bool Level::SaveToFile(const std::string& filename) {
    std::ofstream file(filename);
    if (!file.is_open()) return false;
    
    file << name << std::endl;
    for (const auto& obstacle : obstacles) {
        file << obstacle.x << " " << obstacle.y << std::endl;
    }
    
    file.close();
    return true;
}

bool Level::LoadFromFile(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) return false;
    
    obstacles.clear();
    std::getline(file, name);
    
    int x, y;
    while (file >> x >> y) {
        obstacles.push_back({x, y});
    }
    
    file.close();
    return true;
}

void Level::Clear() {
    obstacles.clear();
    name = "New Level";
}

void Level::AddObstacle(GridPos pos) {
    auto it = std::find(obstacles.begin(), obstacles.end(), pos);
    if (it == obstacles.end()) {
        obstacles.push_back(pos);
    }
}

void Level::RemoveObstacle(GridPos pos) {
    auto it = std::find(obstacles.begin(), obstacles.end(), pos);
    if (it != obstacles.end()) {
        obstacles.erase(it);
    }
}