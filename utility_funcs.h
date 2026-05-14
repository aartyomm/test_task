#pragma once

#include <vector>
#include <string>
#include "data.h"

std::vector<std::string> split(const std::string& str, char delimiter);

bool parseResourceType(const std::string& str, ResourceType& type);
