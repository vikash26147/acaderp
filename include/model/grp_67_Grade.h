// Group 67
#pragma once

#include <string>

class Grade {
public:
    static Grade fromSymbol(const std::string& symbol);

    const std::string& symbol() const noexcept;
    int points() const noexcept;
    bool isPass() const noexcept;
    bool isFinal() const noexcept;

private:
    Grade(std::string symbol, int points, bool pass, bool finalGrade);

    std::string symbol_;
    int points_;
    bool pass_;
    bool final_;
};
