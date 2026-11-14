// Group 67
#include "model/grp_67_Course.h"

#include "exceptions/grp_67_ErpException.h"

#include <utility>

Course::Course(std::string code, int credits, CourseCategory category,
               std::vector<Prerequisite> prerequisites,
               std::vector<std::string> antiRequisites)
    : code_(std::move(code)),
      credits_(credits),
      category_(category),
      prerequisites_(std::move(prerequisites)),
      antiRequisites_(std::move(antiRequisites)) {
    validateCommon(code_, credits_);
}

void Course::validateCommon(const std::string& code, int credits) {
    if (code.empty() || credits < 0 || credits > 24) {
        throw InvalidCourseException("Invalid common course definition");
    }
}

const std::string& Course::code() const noexcept {
    return code_;
}

int Course::credits() const noexcept {
    return credits_;
}

CourseCategory Course::category() const noexcept {
    return category_;
}

const std::vector<Prerequisite>& Course::prerequisites() const noexcept {
    return prerequisites_;
}

const std::vector<std::string>& Course::antiRequisites() const noexcept {
    return antiRequisites_;
}
