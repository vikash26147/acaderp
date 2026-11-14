#include "utils/grp_67_Term.h"

#include "exceptions/grp_67_ErpException.h"

#include <string>

Term::Term(int year, int semester) : year_(year), semester_(semester) {
    if (year < 0 || year > 9999 || semester < 1 || semester > 3) {
        throw ParseException("Invalid academic term");
    }
}

Term Term::parse(const std::string& value) {
    if (value.size() != 6 || value[4] != '-' ||
        value[0] < '0' || value[0] > '9' ||
        value[1] < '0' || value[1] > '9' ||
        value[2] < '0' || value[2] > '9' ||
        value[3] < '0' || value[3] > '9' ||
        value[5] < '1' || value[5] > '3') {
        throw ParseException("Invalid academic term: " + value);
    }

    const int year = std::stoi(value.substr(0, 4));
    const int semester = value[5] - '0';
    return Term(year, semester);
}

int Term::year() const noexcept {
    return year_;
}

int Term::semester() const noexcept {
    return semester_;
}

std::string Term::toString() const {
    return std::to_string(year_) + "-" + std::to_string(semester_);
}

bool Term::operator==(const Term& other) const noexcept {
    return year_ == other.year_ && semester_ == other.semester_;
}

bool Term::operator!=(const Term& other) const noexcept {
    return !(*this == other);
}

bool Term::operator<(const Term& other) const noexcept {
    return year_ < other.year_ ||
           (year_ == other.year_ && semester_ < other.semester_);
}

bool Term::operator>(const Term& other) const noexcept {
    return other < *this;
}

bool Term::operator<=(const Term& other) const noexcept {
    return !(*this > other);
}

bool Term::operator>=(const Term& other) const noexcept {
    return !(*this < other);
}
