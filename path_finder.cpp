#include "path_finder.h"

#include <queue>
#include <algorithm>

std::vector<int> PathFinder::restorePath(int target, const std::unordered_map<int, int>& parent) {
    std::vector<int> path;
    int current = target;
    while(parent.find(current) != parent.end()) { // while(parent.contains(current)) { // C++ 20
        path.push_back(current);
        current = parent.at(current);
    }
    std::reverse(path.begin(), path.end());
    return path;
}

std::vector<int> PathFinder::pathToNearestUnvisited(const Dungeon& dungeon, const BotState& state) {
    std::queue<int> q;
    std::unordered_set<int> used;
    std::unordered_map<int, int> parent;
    q.push(state.currentRoom);
    used.insert(state.currentRoom);
    while(!q.empty()) {
        int v = q.front();
        q.pop();
        const Room& room = dungeon.rooms.at(v);
        std::vector<int> neighbours = room.neighbours;
        std::sort(neighbours.begin(),neighbours.end());

        for(int to : neighbours) {
            if(used.find(to) != used.end()) // if(used.contains(to)) // C++ 20
                continue;

            used.insert(to);
            parent[to] = v;
            if(state.visited.find(to) == state.visited.end()) // if(!state.visited.contains(to)) // C++ 20
                return restorePath(to, parent);

            q.push(to);
        }
    }
    return {};
}

std::vector<int> PathFinder::shortestPathToStart(const Dungeon& dungeon, const BotState& state) {
    std::queue<int> q;
    std::unordered_set<int> used;
    std::unordered_map<int, int> parent;
    q.push(state.currentRoom);
    used.insert(state.currentRoom);
    while(!q.empty()) {
        int v = q.front();
        q.pop();
        if(v == 0)
            return restorePath(0, parent);
        const Room& room = dungeon.rooms.at(v);
        std::vector<int> neighbours;
        for(int to : room.neighbours) {
            if(state.visited.find(to) != state.visited.end()) // if(state.visited.contains(to)) // C++ 20
                neighbours.push_back(to);
        }
        std::sort(neighbours.begin(),neighbours.end());

        for(int to : neighbours) {
            if(used.find(to) != used.end()) // if(used.contains(to)) // C++ 20
                continue;
            used.insert(to);
            parent[to] = v;
            q.push(to);
        }
    }

    return {};
}
