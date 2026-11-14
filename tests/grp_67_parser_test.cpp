// Group 67

#include "parser/grp_67_CommandParser.h"

#include <cassert>

int main() {
    assert(CommandParser::isIgnored(""));
    assert(CommandParser::isIgnored("   "));
    assert(CommandParser::isIgnored("  # comment"));
    assert(!CommandParser::isIgnored("PROGRAM total=20"));
    auto tokens = CommandParser::tokenize("COURSE\tCS101 REGULAR 4 CORE");
    assert(tokens.size() == 5 && tokens[0] == "COURSE" && tokens[1] == "CS101");
    assert(CommandParser::tokenize("  ").empty());
}
