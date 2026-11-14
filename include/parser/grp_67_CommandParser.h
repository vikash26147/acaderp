// Group 67
#pragma once

#include <string>
#include <vector>

class CommandParser {
public:
    static std::vector<std::string> tokenize(const std::string& line);
    static bool isIgnored(const std::string& line);
};
