#include "trail.hpp"
#include "raylib.h"
#include "ball/ball.hpp"


void update_trail(std::vector <std::pair<float, float>>& trails){
    
    // guard: trail cant be empty
if (trails.empty()) {
    trails.push_back({BallPos.x, BallPos.y});
    return;
}

    if ((BallPos.x - trails.back().first) * (BallPos.x - trails.back().first)  + ( BallPos.y - trails.back().second) * ( BallPos.y - trails.back().second) > 5){
        trails.push_back({BallPos.x,BallPos.y});
    }
    
    if (trails.size() > 50){
        trails.erase(trails.begin());
    }
}

void draw_trail(const std::vector<std::pair<float, float>>& trails){
        for (std::size_t i = 0; i + 1 < trails.size(); i++) {
        DrawLineEx(
            {trails[i].first, trails[i].second},
            {trails[i + 1].first, trails[i + 1].second},
            3.0f, BLUE
        );
    }
}