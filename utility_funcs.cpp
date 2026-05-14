#include "utility_funcs.h"
#include <string>

std::vector<std::string> split(const std::string& str, char delimiter) {
    std::vector<std::string> result;
    std::string current;
    for(char ch : str) {
        if(ch == delimiter) {
            result.push_back(current);
            current.clear();
        }
        else if(std::isdigit(ch)) {
            current += ch;
        }
        else {
            return {};
        }
    }
    result.push_back(current);
    return result;
}

bool parseResourceType(const std::string& str, ResourceType& type) {
    if(str == "iron") {
        type = ResourceType::iron;
        return true;
    }
    if(str == "gold") {
        type = ResourceType::gold;
        return true;
    }
    if(str == "gems") {
        type = ResourceType::gems;
        return true;
    }
    if(str == "exp") {
        type = ResourceType::exp;
        return true;
    }
    return false;
}