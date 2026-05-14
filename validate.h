#pragma once

#include <string>
#include "data.h"

bool validateAndLoad(const std::string& filename, Dungeon& dungeon, int& food, ResourceType& target, std::string& errorLine);
