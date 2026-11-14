// Group 67
#include "model/grp_67_Attempt.h"

#include "exceptions/grp_67_ErpException.h"

#include <utility>

Attempt::Attempt(std::shared_ptr<const Course> course, const Term& term)
    : course_(std::move(course)), term_(term) {
    if (!course_) {
        throw InvalidCourseException("Attempt requires a valid course");
    }
}

const Course& Attempt::course() const noexcept {
    return *course_;
}

const std::shared_ptr<const Course>& Attempt::coursePtr() const noexcept {
    return course_;
}

const Term& Attempt::term() const noexcept {
    return term_;
}

const std::vector<Grade>& Attempt::gradeHistory() const noexcept {
    return gradeHistory_;
}

void Attempt::addGrade(const Grade& grade) {
    course_->validateGrade(grade);

    if (course_->type() == CourseType::Thesis) {
        throw GradeTypeMismatchException(
            "Thesis progress grades must be managed by ThesisRecord");
    }

    if (gradeHistory_.empty()) {
        gradeHistory_.push_back(grade);
        return;
    }

    const Grade& previous = gradeHistory_.back();
    if (previous.symbol() != "I") {
        throw GradeAlreadyFinalException("Attempt already has a final grade");
    }

    if (!grade.isFinal()) {
        throw GradeTypeMismatchException("Incomplete grade must be replaced by a final grade");
    }

    gradeHistory_.push_back(grade);
}

bool Attempt::hasOpenRegistration() const noexcept {
    return gradeHistory_.empty() || !gradeHistory_.back().isFinal();
}

bool Attempt::hasFinalGrade() const noexcept {
    if (course_->type() == CourseType::Thesis || gradeHistory_.empty()) {
        return false;
    }
    return gradeHistory_.back().isFinal();
}

const Grade* Attempt::latestGrade() const noexcept {
    if (gradeHistory_.empty()) {
        return nullptr;
    }
    return &gradeHistory_.back();
}

const Grade* Attempt::finalGrade() const noexcept {
    if (!hasFinalGrade()) {
        return nullptr;
    }
    return &gradeHistory_.back();
}
