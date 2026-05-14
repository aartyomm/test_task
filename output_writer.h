#pragma once

#include <fstream>
#include <string>
#include "data.h"

class OutputWriter {
    std::ofstream out;

public:
    OutputWriter(const std::string& filename);
    void writeGo(int roomId);
    void writeCollect(ResourceType type);
    void writeState(const Room& room);
    void writeResult(const ResourcePool& collected, int totalValue);
};
