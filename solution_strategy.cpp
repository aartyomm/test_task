#include "solution_strategy.h"
#include "strat_utility_funcs.h"
#include "path_finder.h"

#include <algorithm>

int AliceStrategy::findNextUnvisitedNeighbour(const Dungeon& dungeon, const BotState& state) {
    const Room& room = dungeon.rooms.at(state.currentRoom);

    std::vector<int> candidates;

    for(int n : room.neighbours) {
        if(state.visited.find(n) == state.visited.end())  // if(!state.visited.contains(n)) // C++ 20
            candidates.push_back(n);
    }

    if(candidates.empty())
        return -1;

    std::sort(candidates.begin(), candidates.end());
    return candidates.front();
}

void AliceStrategy::run(Dungeon& dungeon, BotState& state, GameEngine& engine) {
    state.visited.insert(0);
    int explorationLimit = state.food / 2;
    int explorationSpent = 0;
    while(explorationSpent < explorationLimit)    {
        int next = findNextUnvisitedNeighbour(dungeon, state);
        if(next == -1) {
            auto path = PathFinder::pathToNearestUnvisited(dungeon, state);
            if(path.empty())
                break;
            bool moved = false;
            for(int roomId : path) {
                if(explorationSpent >= explorationLimit)
                    break;
                engine.moveTo(roomId);
                explorationSpent++;
                moved = true;
                Room& room = dungeon.rooms.at(state.currentRoom);
                if(hasCollectableResources(room)) {
                    ResourceType best = getBestResource(room, state.target);
                    engine.collect(best);
                }
            }
            if(!moved)
                break;
            continue;
        }
        engine.moveTo(next);
        explorationSpent++;
        Room& room = dungeon.rooms.at(state.currentRoom);
        if(hasCollectableResources(room)) {
            ResourceType best = getBestResource(room, state.target);
            engine.collect(best);
        }
    }

    auto returnPath = PathFinder::shortestPathToStart(dungeon, state);
    for(size_t i = 0; i < returnPath.size(); ++i) {
        Room& current = dungeon.rooms.at(state.currentRoom);
        auto resources = getResourcesByPriority(current, state.target);
        int requiredFood = static_cast<int>(returnPath.size() - i);
        for(ResourceType type : resources) {
            if(state.food > requiredFood)
                engine.collect(type);
            else
                break;
        }
        engine.moveTo(returnPath[i]);
    }
    engine.finish();
}
