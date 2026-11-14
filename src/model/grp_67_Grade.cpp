// Group 67
#include "model/grp_67_Grade.h"

#include "exceptions/grp_67_ErpException.h"

#include <utility>

Grade::Grade(std::string symbol, int points, bool pass, bool finalGrade)
    : symbol_(std::move(symbol)),
      points_(points),
      pass_(pass),
      final_(finalGrade) {}

Grade Grade::fromSymbol(const std::string& symbol) {
    if (symbol == "A") {
        return Grade(symbol, 10, true, true);
    }
    if (symbol == "A-") {
        return Grade(symbol, 9, true, true);
    }
    if (symbol == "B") {
        return Grade(symbol, 8, true, true);
    }
    if (symbol == "B-") {
        return Grade(symbol, 7, true, true);
    }
    if (symbol == "C") {
        return Grade(symbol, 6, true, true);
    }
    if (symbol == "C-") {
        return Grade(symbol, 5, true, true);
    }
    if (symbol == "D") {
        return Grade(symbol, 4, true, true);
    }
    if (symbol == "E") {
        return Grade(symbol, 2, false, true);
    }
    if (symbol == "F") {
        return Grade(symbol, 0, false, true);
    }
    if (symbol == "S") {
        return Grade(symbol, 0, true, true);
    }
    if (symbol == "X") {
        return Grade(symbol, 0, false, true);
    }
    if (symbol == "I") {
        return Grade(symbol, 0, false, false);
    }

    throw InvalidGradeSymbolException("Invalid grade symbol: " + symbol);
}

const std::string& Grade::symbol() const noexcept {
    return symbol_;
}

int Grade::points() const noexcept {
    return points_;
}

bool Grade::isPass() const noexcept {
    return pass_;
}

bool Grade::isFinal() const noexcept {
    return final_;
}
