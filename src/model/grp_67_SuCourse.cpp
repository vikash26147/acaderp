// Group 67
#include "model/grp_67_SuCourse.h"

#include "exceptions/grp_67_ErpException.h"

#include <utility>

SuCourse::SuCourse(std::string code, int credits, CourseCategory category,
                   std::vector<Prerequisite> prerequisites,
                   std::vector<std::string> antiRequisites)
    : Course(std::move(code), credits, category, std::move(prerequisites),
             std::move(antiRequisites)) {
    if (credits < 0 || credits > 24) {
        throw InvalidCourseException("Invalid SU course credits");
    }
}

CourseType SuCourse::type() const noexcept {
    return CourseType::Satisfactory;
}

void SuCourse::validateGrade(const Grade& grade) const {
    if (grade.symbol() != "S" && grade.symbol() != "X" && grade.symbol() != "I") {
        throw GradeTypeMismatchException("Grade is not valid for an SU course");
    }
}

bool SuCourse::countsInGpa(const Grade&) const noexcept {
    return false;
}

bool SuCourse::earnsCredits(const Grade& grade) const noexcept {
    return grade.symbol() == "S";
}
