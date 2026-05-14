#pragma once

#include "data.h"

#include <vector>

class PathFinder {
public:
    static std::vector<int> pathToNearestUnvisited(const Dungeon& dungeon, const BotState& state);
    static std::vector<int> shortestPathToStart(const Dungeon& dungeon, const BotState& state);

private:
    static std::vector<int> restorePath(int target, const std::unordered_map<int, int>& parent);
};
