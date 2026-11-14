// Group 67
#pragma once

#include "model/grp_67_Grade.h"
#include "utils/grp_67_Term.h"

#include <optional>
#include <vector>

enum class ThesisState {
    Registered,
    InProgress,
    AtRisk,
    Terminated,
    Final
};

struct ThesisProgress {
    Term term;
    Grade grade;
};

class ThesisRecord {
public:
    explicit ThesisRecord(const Term& registrationTerm);

    ThesisState state() const noexcept;
    const Term& registrationTerm() const noexcept;
    const std::vector<ThesisProgress>& progressHistory() const noexcept;
    const std::optional<Grade>& finalGrade() const noexcept;
    const std::optional<Term>& lastProgressTerm() const noexcept;

    void submitProgress(const Term& term, const Grade& grade);
    void convert(const Grade& letterGrade);

private:
    Term registrationTerm_;
    ThesisState state_;
    std::vector<ThesisProgress> progressHistory_;
    std::optional<Grade> finalGrade_;
    std::optional<Term> lastProgressTerm_;
    int consecutiveUnsatisfactory_;
};
