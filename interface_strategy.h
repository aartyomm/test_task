#pragma once

#include "data.h"
#include "bot_engine.h"

class IBotStrategy {
public:
    virtual ~IBotStrategy() = default;
    virtual void run(Dungeon& dungeon, BotState& state, GameEngine& engine) = 0;
};
