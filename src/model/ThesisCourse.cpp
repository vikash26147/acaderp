#include "model/ThesisCourse.h"

#include "exceptions/ErpException.h"

#include <utility>

ThesisCourse::ThesisCourse(std::string code, int credits, CourseCategory category,
                           std::vector<Prerequisite> prerequisites,
                           std::vector<std::string> antiRequisites)
    : Course(std::move(code), credits, category, std::move(prerequisites),
             std::move(antiRequisites)) {
    if (credits < 1 || category == CourseCategory::MandatorySu) {
        throw InvalidCourseException("Invalid thesis course definition");
    }
}

CourseType ThesisCourse::type() const noexcept {
    return CourseType::Thesis;
}

void ThesisCourse::validateGrade(const Grade& grade) const {
    if (grade.symbol() != "S" && grade.symbol() != "X") {
        throw GradeTypeMismatchException("Thesis progress grade must be S or X");
    }
}

bool ThesisCourse::countsInGpa(const Grade& grade) const noexcept {
    return grade.isFinal() && grade.symbol() != "S" && grade.symbol() != "X";
}

bool ThesisCourse::earnsCredits(const Grade& grade) const noexcept {
    return countsInGpa(grade) && grade.isPass();
}
