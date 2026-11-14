// Group 67
#include "parser/grp_67_CommandParser.h"

#include "exceptions/grp_67_ErpException.h"

#include <cctype>
#include <sstream>

bool CommandParser::isIgnored(const std::string& line) {
    for (unsigned char ch : line) {
        if (!std::isspace(ch)) {
            return ch == '#';
        }
    }
    return true;
}

std::vector<std::string> CommandParser::tokenize(const std::string& line) {
    std::istringstream input(line);
    std::vector<std::string> tokens;
    std::string token;
    while (input >> token) tokens.push_back(token);
    if (!tokens.empty() && !tokens.back().empty() && tokens.back().back() == '\r') {
        tokens.back().pop_back();
    }
    return tokens;
}
