#pragma once

#include "bot_engine.h"
#include "interface_strategy.h"

class AliceStrategy : public IBotStrategy {
public:
    void run(Dungeon& dungeon, BotState& state, GameEngine& engine) override;

private:
    int findNextUnvisitedNeighbour(const Dungeon& dungeon, const BotState& state);
};
