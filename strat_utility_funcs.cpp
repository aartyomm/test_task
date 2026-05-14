#include <algorithm>
#include "strat_utility_funcs.h"

int getResourceValue(ResourceType type, ResourceType target) {
    int value = BASE_VALUES[static_cast<int>(type)];
    if(type == target)
        value *= 2;
    return value;
}

bool hasCollectableResources(const Room& room) {
    return room.resources.iron > 0 || room.resources.gold > 0 ||
           room.resources.gems > 0 || room.resources.exp > 0;
}

ResourceType getBestResource(const Room& room, ResourceType target) {
    int bestValue = -1;
    ResourceType bestType = ResourceType::iron;

    std::array<std::pair<ResourceType, int>, 4> data = {{
                     {ResourceType::iron, room.resources.iron},
                     {ResourceType::gold, room.resources.gold},
                     {ResourceType::gems, room.resources.gems},
                     {ResourceType::exp, room.resources.exp}
    }};

    for(const auto& [type, amount] : data) {
        if(amount <= 0)
            continue;
        int value = getResourceValue(type, target);
        if(value > bestValue) {
            bestValue = value;
            bestType = type;
        }
    }

    return bestType;
}

std::vector<ResourceType> getResourcesByPriority(const Room& room, ResourceType target) {
    std::vector<std::pair<int, ResourceType>> data;
    auto add = [&](ResourceType type, int amount)    {
        if(amount > 0)
            data.push_back({amount * getResourceValue(type, target), type});
    };

    add(ResourceType::iron, room.resources.iron);
    add(ResourceType::gold, room.resources.gold);
    add(ResourceType::gems, room.resources.gems);
    add(ResourceType::exp, room.resources.exp);

    std::sort(data.begin(),data.end(),
            [](const auto& a, const auto& b) {
                return a.first > b.first;
            }
    );
    std::vector<ResourceType> result;
    for(const auto& [_, type] : data){
        result.push_back(type);
    }
    return result;
}
