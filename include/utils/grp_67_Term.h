// Group 67
#pragma once

#include <string>

class Term {
public:
    Term(int year, int semester);

    static Term parse(const std::string& value);

    int year() const noexcept;
    int semester() const noexcept;
    std::string toString() const;

    bool operator==(const Term& other) const noexcept;
    bool operator!=(const Term& other) const noexcept;
    bool operator<(const Term& other) const noexcept;
    bool operator>(const Term& other) const noexcept;
    bool operator<=(const Term& other) const noexcept;
    bool operator>=(const Term& other) const noexcept;

private:
    int year_;
    int semester_;
};
