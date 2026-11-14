// Group 67
#pragma once

#include "model/grp_67_Grade.h"

#include <string>
#include <vector>

enum class CourseType {
    Regular,
    Satisfactory,
    Thesis
};

enum class CourseCategory {
    Core,
    Elective,
    MandatorySu,
    Open
};

struct Prerequisite {
    std::string courseCode;
    std::string minimumGrade;
};

class Course {
public:
    Course(std::string code, int credits, CourseCategory category,
           std::vector<Prerequisite> prerequisites = {},
           std::vector<std::string> antiRequisites = {});
    virtual ~Course() = default;

    const std::string& code() const noexcept;
    int credits() const noexcept;
    CourseCategory category() const noexcept;
    const std::vector<Prerequisite>& prerequisites() const noexcept;
    const std::vector<std::string>& antiRequisites() const noexcept;

    virtual CourseType type() const noexcept = 0;
    virtual void validateGrade(const Grade& grade) const = 0;
    virtual bool countsInGpa(const Grade& grade) const noexcept = 0;
    virtual bool earnsCredits(const Grade& grade) const noexcept = 0;

protected:
    static void validateCommon(const std::string& code, int credits);

private:
    std::string code_;
    int credits_;
    CourseCategory category_;
    std::vector<Prerequisite> prerequisites_;
    std::vector<std::string> antiRequisites_;
};
