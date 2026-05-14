#include "data.h"

void Dungeon::addRoom(const Room& room) {
    rooms[room.id] = room;
}

bool Dungeon::hasRoom(int id) const {
    return rooms.find(id) != rooms.end(); // return rooms.contains(id); //C++ 20
}
