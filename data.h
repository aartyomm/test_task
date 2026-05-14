#pragma once

#include <array>
#include <vector>
#include <unordered_set>
#include <unordered_map>

enum class ResourceType { iron, gold, gems, exp };

constexpr std::array<int, 4> BASE_VALUES = {7, 11, 23, 1};

struct ResourcePool {
    int iron = 0;
    int gold = 0;
    int gems = 0;
    int exp = 0;
};

struct Room {
    int id;
    ResourcePool resources;
    std::vector<int> neighbours;
    bool firstCollectionDone = false;
};

struct BotState {
    int currentRoom = 0;
    int food = 0;
    ResourceType target;
    ResourcePool collected;
    std::unordered_set<int> visited;
};

class Dungeon {
public:
    std::unordered_map<int, Room> rooms;
    void addRoom(const Room& room);
    bool hasRoom(int id) const;
};
