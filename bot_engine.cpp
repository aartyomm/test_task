#include "bot_engine.h"

static int getResourceValue(ResourceType type) {
    return BASE_VALUES[static_cast<int>(type)];
}

GameEngine::GameEngine(Dungeon& dungeon, BotState& state, OutputWriter& writer) : dungeon(dungeon), state(state), writer(writer) {}

bool GameEngine::moveTo(int roomId) {
    Room& current = dungeon.rooms.at(state.currentRoom);
    bool connected = false;
    for(int n : current.neighbours) {
        if(n == roomId) {
            connected = true;
            break;
        }
    }
    if(!connected)
        return false;
    if(state.food <= 0)
        return false;

    state.food--;
    state.currentRoom = roomId;
    state.visited.insert(roomId);
    writer.writeGo(roomId);

    if(roomId != 0) {
        writer.writeState(dungeon.rooms.at(roomId));
    }

    return true;
}

bool GameEngine::collect(ResourceType type) {
    Room& room = dungeon.rooms.at(state.currentRoom);
    int* ptr = nullptr;

    switch(type) {
        case ResourceType::iron:
            ptr = &room.resources.iron;
            break;

        case ResourceType::gold:
            ptr = &room.resources.gold;
            break;

        case ResourceType::gems:
            ptr = &room.resources.gems;
            break;

        case ResourceType::exp:
            ptr = &room.resources.exp;
            break;
    }

    if(*ptr <= 0)
        return false;

    if(room.firstCollectionDone) {
        if(state.food <= 0) {
            return false;
        }
        state.food--;
    }

    room.firstCollectionDone = true;
    int amount = *ptr;
    switch(type) {
        case ResourceType::iron:
            state.collected.iron += amount;
            break;

        case ResourceType::gold:
            state.collected.gold += amount;
            break;

        case ResourceType::gems:
            state.collected.gems += amount;
            break;

        case ResourceType::exp:
            state.collected.exp += amount;
            break;
    }

    *ptr = -1;

    writer.writeCollect(type);
    writer.writeState(room);

    return true;
}

int GameEngine::calculateTotalValue() const {
    int result = 0;

    auto valueOf = [&](ResourceType type) {
        int value = getResourceValue(type);
        if(type == state.target)
            value *= 2;
        return value;
    };
    result += state.collected.iron * valueOf(ResourceType::iron);
    result += state.collected.gold * valueOf(ResourceType::gold);
    result += state.collected.gems * valueOf(ResourceType::gems);
    result += state.collected.exp * valueOf(ResourceType::exp);

    return result;
}

void GameEngine::finish(){
    writer.writeResult(state.collected,calculateTotalValue());
}
