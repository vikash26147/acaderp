// Group 67
#include "core/grp_67_ProgramRules.h"

#include "exceptions/grp_67_ErpException.h"

#include <cctype>
#include <stdexcept>

namespace {
int integerValue(const std::string& value) {
    try {
        std::size_t used = 0;
        int result = std::stoi(value, &used);
        if (used != value.size()) {
            throw ParseException("Invalid PROGRAM integer");
        }
        return result;
    } catch (const ErpException&) {
        throw;
    } catch (...) {
        throw ParseException("Invalid PROGRAM integer");
    }
}

int decimalHundredths(const std::string& value) {
    const std::size_t dot = value.find('.');
    if (dot == std::string::npos || value.size() - dot != 3) {
        throw ParseException("PROGRAM GPA must have two decimal places");
    }
    int whole = integerValue(value.substr(0, dot));
    int fraction = integerValue(value.substr(dot + 1));
    if (whole < 0 || fraction < 0 || fraction > 99) {
        throw ParseException("Invalid PROGRAM GPA");
    }
    return whole * 100 + fraction;
}
}

void ProgramRules::set(const std::string& key, const std::string& value) {
    if (key == "total") totalCredits = integerValue(value);
    else if (key == "elective") electiveCredits = integerValue(value);
    else if (key == "mingpa") minimumGpaHundredths = decimalHundredths(value);
    else if (key == "thesis_min_grade") {
        Grade grade = Grade::fromSymbol(value);
        if (grade.symbol() == "I" || grade.symbol() == "S" || grade.symbol() == "X") {
            throw ParseException("Invalid thesis minimum grade");
        }
        thesisMinimumGrade = value;
    }
    else if (key == "thesis_min_credits") thesisMinimumCredits = integerValue(value);
    else if (key == "thesis_min_gpa") thesisMinimumGpaHundredths = decimalHundredths(value);
    else if (key == "maxload") maximumLoad = integerValue(value);
    else throw ParseException("Unknown PROGRAM key: " + key);

    if (totalCredits < 0 || electiveCredits < 0 || thesisMinimumCredits < 0 ||
        maximumLoad < 0 || minimumGpaHundredths < 0 ||
        thesisMinimumGpaHundredths < 0) {
        throw ParseException("PROGRAM values cannot be negative");
    }
}
