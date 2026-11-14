// Group 67
#pragma once

#include "model/grp_67_Attempt.h"

#include <string>
#include <vector>

class Student {
public:
    Student(std::string roll, std::string name);

    const std::string& roll() const noexcept;
    const std::string& name() const noexcept;
    const std::vector<Attempt>& attempts() const noexcept;

    void addAttempt(Attempt attempt);
    Attempt* findAttempt(const std::string& courseCode, const Term& term) noexcept;
    const Attempt* findAttempt(const std::string& courseCode,
                               const Term& term) const noexcept;
    const Attempt* countingAttempt(const std::string& courseCode) const noexcept;
    bool hasOpenAttempt(const std::string& courseCode) const noexcept;

    bool improvementUsed(const std::string& courseCode) const noexcept;
    void markImprovementUsed(const std::string& courseCode);

private:
    std::string roll_;
    std::string name_;
    std::vector<Attempt> attempts_;
    std::vector<std::string> improvedCourses_;
};
