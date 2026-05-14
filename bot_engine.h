#pragma once

#include "data.h"
#include "output_writer.h"

class GameEngine {
    Dungeon& dungeon;
    BotState& state;
    OutputWriter& writer;

public:
    GameEngine(Dungeon& dungeon, BotState& state, OutputWriter& writer);

    bool moveTo(int roomId);

    bool collect(ResourceType type);

    void printCurrentState();

    int calculateTotalValue() const;

    void finish();
};
