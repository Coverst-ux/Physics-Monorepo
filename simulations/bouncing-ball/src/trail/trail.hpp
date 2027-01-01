#pragma once
#include <vector>
#include <utility>
#include "raylib.h"

void update_trail(std::vector <std::pair<float, float>>& trails, Vector2 position);
void draw_trail(const std::vector<std::pair<float, float>>& trails);