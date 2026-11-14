// Group 67
#pragma once

#include "model/grp_67_Grade.h"

#include <string>

struct ProgramRules {
    int totalCredits = 160;
    int electiveCredits = 24;
    int minimumGpaHundredths = 500;
    std::string thesisMinimumGrade = "C";
    int thesisMinimumCredits = 100;
    int thesisMinimumGpaHundredths = 600;
    int maximumLoad = 24;

    void set(const std::string& key, const std::string& value);
};
