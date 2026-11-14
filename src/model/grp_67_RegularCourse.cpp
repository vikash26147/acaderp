// Group 67
#include "model/grp_67_RegularCourse.h"

#include "exceptions/grp_67_ErpException.h"

RegularCourse::RegularCourse(std::string code, int credits, CourseCategory category,
                             std::vector<Prerequisite> prerequisites,
                             std::vector<std::string> antiRequisites)
    : Course(std::move(code), credits, category, std::move(prerequisites),
             std::move(antiRequisites)) {
    if (credits < 1 || category == CourseCategory::MandatorySu) {
        throw InvalidCourseException("Invalid regular course definition");
    }
}

CourseType RegularCourse::type() const noexcept {
    return CourseType::Regular;
}

void RegularCourse::validateGrade(const Grade& grade) const {
    if (grade.symbol() == "S" || grade.symbol() == "X") {
        throw GradeTypeMismatchException("Grade is not valid for a regular course");
    }
}

bool RegularCourse::countsInGpa(const Grade& grade) const noexcept {
    return grade.isFinal();
}

bool RegularCourse::earnsCredits(const Grade& grade) const noexcept {
    return grade.isFinal() && grade.isPass();
}
