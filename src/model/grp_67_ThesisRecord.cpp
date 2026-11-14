// Group 67
#include "model/grp_67_ThesisRecord.h"

#include "exceptions/grp_67_ErpException.h"

ThesisRecord::ThesisRecord(const Term& registrationTerm)
    : registrationTerm_(registrationTerm),
      state_(ThesisState::Registered),
      consecutiveUnsatisfactory_(0) {}

ThesisState ThesisRecord::state() const noexcept {
    return state_;
}

const Term& ThesisRecord::registrationTerm() const noexcept {
    return registrationTerm_;
}

const std::vector<ThesisProgress>& ThesisRecord::progressHistory() const noexcept {
    return progressHistory_;
}

const std::optional<Grade>& ThesisRecord::finalGrade() const noexcept {
    return finalGrade_;
}

const std::optional<Term>& ThesisRecord::lastProgressTerm() const noexcept {
    return lastProgressTerm_;
}

void ThesisRecord::submitProgress(const Term& term, const Grade& grade) {
    if (state_ == ThesisState::Terminated) {
        throw ThesisTerminatedException("Thesis has been terminated");
    }
    if (state_ == ThesisState::Final) {
        throw GradeAlreadyFinalException("Thesis is already final");
    }
    if (term < registrationTerm_ ||
        (lastProgressTerm_.has_value() && term <= *lastProgressTerm_)) {
        throw InvalidThesisTransitionException("Thesis progress term is out of order");
    }
    if (grade.symbol() != "S" && grade.symbol() != "X") {
        throw GradeTypeMismatchException("Thesis progress grade must be S or X");
    }

    progressHistory_.push_back(ThesisProgress{term, grade});
    lastProgressTerm_ = term;

    if (grade.symbol() == "X") {
        ++consecutiveUnsatisfactory_;
        state_ = consecutiveUnsatisfactory_ >= 2
                     ? ThesisState::Terminated
                     : ThesisState::AtRisk;
        return;
    }

    consecutiveUnsatisfactory_ = 0;
    state_ = ThesisState::InProgress;
}

void ThesisRecord::convert(const Grade& letterGrade) {
    if (state_ == ThesisState::Registered || state_ == ThesisState::AtRisk) {
        throw InvalidThesisTransitionException(
            "Only an in-progress thesis can be converted");
    }
    if (state_ == ThesisState::Terminated) {
        throw ThesisTerminatedException("Terminated thesis cannot be converted");
    }
    if (state_ == ThesisState::Final) {
        throw GradeAlreadyFinalException("Thesis is already final");
    }

    const std::string& symbol = letterGrade.symbol();
    if (symbol == "S" || symbol == "X" || symbol == "I") {
        throw GradeTypeMismatchException("Thesis conversion requires a letter grade");
    }

    finalGrade_ = letterGrade;
    state_ = ThesisState::Final;
}
