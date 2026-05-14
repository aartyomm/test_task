#pragma once

#include "data.h"
#include <vector>

int getResourceValue(ResourceType type, ResourceType target);

ResourceType getBestResource(const Room& room, ResourceType target);

bool hasCollectableResources(const Room& room);

std::vector<ResourceType> getResourcesByPriority(const Room& room, ResourceType target);
