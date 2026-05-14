#include "output_writer.h"

static std::string resourceToString(ResourceType type) {
    switch(type) {
        case ResourceType::iron: return "iron";
        case ResourceType::gold: return "gold";
        case ResourceType::gems: return "gems";
        case ResourceType::exp: return "exp";
    }
    return "";
}

OutputWriter::OutputWriter(const std::string& filename) : out(filename) {}

void OutputWriter::writeGo(int roomId) {
    out << "go " << roomId << '\n';
}

void OutputWriter::writeCollect(ResourceType type) {
    out << "collect " << resourceToString(type) << '\n';
}

void OutputWriter::writeState(const Room& room) {
    auto printValue = [&](int x) {
        if(x == -1)
            out << "_";
        else
            out << x;
    };

    out << "state " << room.id << " ";
    printValue(room.resources.iron);
    out << " ";
    printValue(room.resources.gold);
    out << " ";
    printValue(room.resources.gems);
    out << " ";
    printValue(room.resources.exp);
    out << '\n';
}

void OutputWriter::writeResult(const ResourcePool& collected, int totalValue) {
    out << "result "
        << collected.iron << " "
        << collected.gold << " "
        << collected.gems << " "
        << collected.exp << " "
        << totalValue
        << '\n';
}
