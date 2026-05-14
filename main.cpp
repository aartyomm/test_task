#include <iostream>
#include <fstream>
#include <sstream>
#include <memory>

#include "utility_funcs.h"
#include "data.h"
#include "output_writer.h"
#include "bot_engine.h"
#include "solution_strategy.h"
#include "validate.h"
#include "interface_strategy.h"

int main(int argc, char* argv[]) {
    if(argc != 2)
        return 1;
    std::string inputFile = argv[1];

    Dungeon dungeon;
    int food;
    ResourceType target;
    std::string errorLine;
    if(!validateAndLoad(inputFile, dungeon, food, target, errorLine)) {
        std::ofstream out("result.txt");
        out << errorLine << '\n';
        return 0;
    }

    BotState state;
    state.food = food;
    state.target = target;
    state.currentRoom = 0;
    OutputWriter writer("result.txt");
    GameEngine engine(dungeon, state, writer);

    std::unique_ptr<IBotStrategy> strategy = std::make_unique<AliceStrategy>();
    strategy->run(dungeon, state, engine);

    return 0;
}
