// Group 67
#include "model/grp_67_Student.h"

#include "exceptions/grp_67_ErpException.h"

#include <algorithm>
#include <utility>

Student::Student(std::string roll, std::string name)
    : roll_(std::move(roll)), name_(std::move(name)) {
    if (roll_.empty() || name_.empty()) {
        throw ParseException("Student roll and name must not be empty");
    }
}

const std::string& Student::roll() const noexcept {
    return roll_;
}

const std::string& Student::name() const noexcept {
    return name_;
}

const std::vector<Attempt>& Student::attempts() const noexcept {
    return attempts_;
}

void Student::addAttempt(Attempt attempt) {
    const auto duplicate = std::find_if(
        attempts_.begin(), attempts_.end(),
        [&attempt](const Attempt& existing) {
            return existing.course().code() == attempt.course().code() &&
                   existing.term() == attempt.term();
        });

    if (duplicate != attempts_.end()) {
        throw DuplicateRegistrationException(
            "Student already has an attempt for this course and term");
    }

    attempts_.push_back(std::move(attempt));
}

Attempt* Student::findAttempt(const std::string& courseCode,
                              const Term& term) noexcept {
    const auto found = std::find_if(
        attempts_.begin(), attempts_.end(),
        [&courseCode, &term](const Attempt& attempt) {
            return attempt.course().code() == courseCode && attempt.term() == term;
        });
    return found == attempts_.end() ? nullptr : &(*found);
}

const Attempt* Student::findAttempt(const std::string& courseCode,
                                    const Term& term) const noexcept {
    const auto found = std::find_if(
        attempts_.begin(), attempts_.end(),
        [&courseCode, &term](const Attempt& attempt) {
            return attempt.course().code() == courseCode && attempt.term() == term;
        });
    return found == attempts_.end() ? nullptr : &(*found);
}

const Attempt* Student::countingAttempt(const std::string& courseCode) const noexcept {
    const Attempt* latest = nullptr;
    for (const Attempt& attempt : attempts_) {
        if (attempt.course().code() != courseCode || !attempt.hasFinalGrade()) {
            continue;
        }
        if (latest == nullptr || latest->term() < attempt.term()) {
            latest = &attempt;
        }
    }
    return latest;
}

bool Student::hasOpenAttempt(const std::string& courseCode) const noexcept {
    return std::any_of(
        attempts_.begin(), attempts_.end(),
        [&courseCode](const Attempt& attempt) {
            return attempt.course().code() == courseCode &&
                   attempt.hasOpenRegistration();
        });
}

bool Student::improvementUsed(const std::string& courseCode) const noexcept {
    return std::find(improvedCourses_.begin(), improvedCourses_.end(), courseCode) !=
           improvedCourses_.end();
}

void Student::markImprovementUsed(const std::string& courseCode) {
    if (improvementUsed(courseCode)) {
        throw AlreadyPassedException("Grade improvement already used for course");
    }
    improvedCourses_.push_back(courseCode);
}
