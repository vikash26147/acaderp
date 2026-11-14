// Group 67
#include "exceptions/grp_67_ErpException.h"

ErpException::ErpException(const std::string& code, const std::string& message)
    : std::runtime_error(message), code_(code) {}

const std::string& ErpException::code() const noexcept {
    return code_;
}

InputException::InputException(const std::string& code, const std::string& message)
    : ErpException(code, message) {}

EntityException::EntityException(const std::string& code, const std::string& message)
    : ErpException(code, message) {}

GradeException::GradeException(const std::string& code, const std::string& message)
    : ErpException(code, message) {}

RegistrationException::RegistrationException(
    const std::string& code, const std::string& message)
    : ErpException(code, message) {}

ComputationException::ComputationException(
    const std::string& code, const std::string& message)
    : ErpException(code, message) {}

ParseException::ParseException(const std::string& message)
    : InputException("E_PARSE", message) {}

DuplicateEntityException::DuplicateEntityException(const std::string& message)
    : EntityException("E_DUPLICATE", message) {}

UnknownStudentException::UnknownStudentException(const std::string& message)
    : EntityException("E_UNKNOWN_STUDENT", message) {}

UnknownCourseException::UnknownCourseException(const std::string& message)
    : EntityException("E_UNKNOWN_COURSE", message) {}

InvalidCourseException::InvalidCourseException(const std::string& message)
    : EntityException("E_COURSE_DEF", message) {}

InvalidGradeSymbolException::InvalidGradeSymbolException(const std::string& message)
    : GradeException("E_GRADE_SYMBOL", message) {}

GradeTypeMismatchException::GradeTypeMismatchException(const std::string& message)
    : GradeException("E_GRADE_TYPE", message) {}

NotRegisteredException::NotRegisteredException(const std::string& message)
    : GradeException("E_NOT_REGISTERED", message) {}

GradeAlreadyFinalException::GradeAlreadyFinalException(const std::string& message)
    : GradeException("E_GRADE_FINAL", message) {}

InvalidThesisTransitionException::InvalidThesisTransitionException(
    const std::string& message)
    : GradeException("E_THESIS_TRANSITION", message) {}

ThesisTerminatedException::ThesisTerminatedException(const std::string& message)
    : GradeException("E_THESIS_TERMINATED", message) {}

AlreadyPassedException::AlreadyPassedException(const std::string& message)
    : RegistrationException("E_ALREADY_PASSED", message) {}

DuplicateRegistrationException::DuplicateRegistrationException(
    const std::string& message)
    : RegistrationException("E_DUP_REG", message) {}

PrerequisiteNotMetException::PrerequisiteNotMetException(const std::string& message)
    : RegistrationException("E_PREREQ", message) {}

AntiRequisiteException::AntiRequisiteException(const std::string& message)
    : RegistrationException("E_ANTIREQ", message) {}

CreditLimitExceededException::CreditLimitExceededException(
    const std::string& message)
    : RegistrationException("E_CREDIT_LIMIT", message) {}

ThesisNotAllowedException::ThesisNotAllowedException(const std::string& message)
    : RegistrationException("E_THESIS_NOT_ALLOWED", message) {}

NoGpaDataException::NoGpaDataException(const std::string& message)
    : ComputationException("E_NO_GPA", message) {}
