// Group 67
#pragma once

#include "model/grp_67_Course.h"

class RegularCourse final : public Course {
public:
    RegularCourse(std::string code, int credits, CourseCategory category,
                  std::vector<Prerequisite> prerequisites = {},
                  std::vector<std::string> antiRequisites = {});

    CourseType type() const noexcept override;
    void validateGrade(const Grade& grade) const override;
    bool countsInGpa(const Grade& grade) const noexcept override;
    bool earnsCredits(const Grade& grade) const noexcept override;
};
