// Group 67
#pragma once

#include "model/grp_67_Course.h"
#include "utils/grp_67_Term.h"

#include <memory>
#include <optional>
#include <vector>

class Attempt {
public:
    Attempt(std::shared_ptr<const Course> course, const Term& term);

    const Course& course() const noexcept;
    const std::shared_ptr<const Course>& coursePtr() const noexcept;
    const Term& term() const noexcept;
    const std::vector<Grade>& gradeHistory() const noexcept;

    void addGrade(const Grade& grade);
    bool hasOpenRegistration() const noexcept;
    bool hasFinalGrade() const noexcept;
    const Grade* latestGrade() const noexcept;
    const Grade* finalGrade() const noexcept;

private:
    std::shared_ptr<const Course> course_;
    Term term_;
    std::vector<Grade> gradeHistory_;
};
