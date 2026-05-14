#include "validate.h"
#include "utility_funcs.h"
#include <fstream>
#include <sstream>

bool validateAndLoad(const std::string& filename, Dungeon& dungeon, int& food, ResourceType& target, std::string& errorLine) {
    auto fail = [&](const std::string& badLine) {
        errorLine = badLine;
        return false;
    };
    std::ifstream input(filename);
    if(!input.is_open())
        return false;
    int N;
    if(!(input >> N))
        return false;
    if(N < 1 || N > 255)
        return fail(std::to_string(N));
    input.ignore();

    for(int i = 0; i < N + 1; ++i) {
        std::string line;
        std::getline(input, line);
        if(line.empty())
            return false;
        std::stringstream ss(line);
        Room room;
        std::string neighboursStr;

        if(!(ss >> room.id >> neighboursStr))
            return fail(line);
        if(room.id < 0 || room.id > N)
            return fail(line);
        auto neighbours = split(neighboursStr, ',');
        if (neighbours.empty())
            return fail(line);

        for(const auto& n : neighbours) {
            try {
                int neighbour = std::stoi(n);
                if(neighbour < 0 || neighbour > N)
                    return fail(line);

                room.neighbours.push_back(neighbour);
            }
            catch(...) {
                return fail(line);
            }
        }
        if(room.id == 0) {
            if(ss >> room.resources.iron) {
                if(!(ss >> room.resources.gold >> room.resources.gems >> room.resources.exp))
                    return fail(line);
            }
        }
        else {
            if(!(ss >> room.resources.iron >> room.resources.gold >> room.resources.gems >> room.resources.exp))
                return fail(line);
        }
        auto checkResource = [](int x){
            return x >= 0 && x <= 255;
        };
        if(!checkResource(room.resources.iron) || !checkResource(room.resources.gold) ||
           !checkResource(room.resources.gems) || !checkResource(room.resources.exp))
            return fail(line);
        dungeon.addRoom(room);
    }

    for(int i = 0; i <= N; ++i) {
        if(!dungeon.hasRoom(i))
            return false;
    }

    for(const auto& [id, room] : dungeon.rooms) {
        for(int neighbour : room.neighbours) {
            if(!dungeon.hasRoom(neighbour))
                return false;
            const auto& neighRoom = dungeon.rooms.at(neighbour);
            bool found = false;
            for(int x : neighRoom.neighbours) {
                if(x == id) {
                    found = true;
                    break;
                }
            }
            if(!found)
                return false;
        }
    }

    std::string lastLine;
    std::getline(input >> std::ws, lastLine);
    std::stringstream ss(lastLine);
    std::string targetStr;
    if(!(ss >> food >> targetStr))
        return fail(lastLine);
    if(food < 2 || food > 255)
        return fail(lastLine);
    if(!parseResourceType(targetStr, target))
        return fail(lastLine);

    return true;
}
