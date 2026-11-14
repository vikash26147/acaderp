// Group 67

#include "services/grp_67_Registrar.h"
#include "exceptions/grp_67_ErpException.h"
#include "model/grp_67_Attempt.h"
#include "model/grp_67_Grade.h"
#include "model/grp_67_RegularCourse.h"
#include "model/grp_67_SuCourse.h"
#include "model/grp_67_ThesisCourse.h"
#include "utils/grp_67_Term.h"
#include <cstdint>
#include <iomanip>
#include <sstream>
#include <tuple>
#include <utility>
#include <algorithm>

namespace {
int parseInteger(const std::string& value) {
    try {
        std::size_t used = 0;
        int result = std::stoi(value, &used);
        if (used != value.size()) throw ParseException("Invalid integer: " + value);
        return result;
    } catch (const ErpException&) { throw; }
    catch (...) { throw ParseException("Invalid integer: " + value); }
}
CourseCategory parseCategory(const std::string& value) {
    if (value == "CORE") return CourseCategory::Core;
    if (value == "ELECTIVE") return CourseCategory::Elective;
    if (value == "MANDATORY_SU") return CourseCategory::MandatorySu;
    if (value == "OPEN") return CourseCategory::Open;
    throw ParseException("Invalid course category: " + value);
}
std::pair<std::string, std::string> splitPair(const std::string& value, char delimiter) {
    const std::size_t pos = value.find(delimiter);
    if (pos == std::string::npos || pos == 0 || pos + 1 == value.size())
        throw ParseException("Invalid course relation: " + value);
    return {value.substr(0, pos), value.substr(pos + 1)};
}
}


std::string Registrar::thesisKey(const std::string& roll, const std::string& code, const Term& term) {
    return roll + "|" + code + "|" + term.toString();
}

void Registrar::configure(const std::vector<std::string>& arguments) {
    if (courseAdded_) throw ParseException("PROGRAM must appear before COURSE");
    if (arguments.empty()) throw ParseException("PROGRAM requires key=value arguments");
    ProgramRules updated = rules_;
    for (const auto& argument : arguments) {
        const auto pair = splitPair(argument, '=');
        updated.set(pair.first, pair.second);
    }
    rules_ = updated;
}

void Registrar::addCourse(const std::vector<std::string>& arguments) {
    if (arguments.size() < 4) throw ParseException("COURSE requires code, type, credits and category");
    const std::string& code = arguments[0];
    if (courses_.count(code)) throw DuplicateEntityException("Course already exists: " + code);
    const int credits = parseInteger(arguments[2]);
    const CourseCategory category = parseCategory(arguments[3]);
    std::vector<Prerequisite> prerequisites;
    std::vector<std::string> antiRequisites;
    for (std::size_t i = 4; i < arguments.size(); ++i) {
        if (arguments[i].rfind("PRE=", 0) == 0) {
            const std::string list = arguments[i].substr(4);
            std::size_t begin = 0;
            while (begin < list.size()) {
                const std::size_t comma = list.find(',', begin);
                const std::string item = list.substr(begin, comma == std::string::npos ? comma : comma - begin);
                const std::size_t colon = item.find(':');
                const std::string prerequisiteCode = item.substr(0, colon);
                if (prerequisiteCode.empty() || prerequisiteCode == code || !courses_.count(prerequisiteCode))
                    throw InvalidCourseException("Prerequisite must be an existing different course");
                const auto prerequisiteCourse = courses_.at(prerequisiteCode);
                std::string minimumSymbol = colon == std::string::npos
                    ? (prerequisiteCourse->type() == CourseType::Satisfactory ? "S" : "D")
                    : item.substr(colon + 1);
                Grade minimum = Grade::fromSymbol(minimumSymbol);
                if (minimum.symbol() == "I" || minimum.symbol() == "X" || minimum.symbol() == "E" || minimum.symbol() == "F" ||
                    (minimum.symbol() == "S" && prerequisiteCourse->type() != CourseType::Satisfactory) ||
                    (minimum.symbol() != "S" && prerequisiteCourse->type() == CourseType::Satisfactory))
                    throw InvalidCourseException("Invalid prerequisite minimum grade");
                prerequisites.push_back({prerequisiteCode, minimumSymbol});
                if (comma == std::string::npos) break;
                begin = comma + 1;
            }
        } else if (arguments[i].rfind("ANTI=", 0) == 0) {
            const std::string list = arguments[i].substr(5);
            std::size_t begin = 0;
            while (begin < list.size()) {
                const std::size_t comma = list.find(',', begin);
                const std::string item = list.substr(begin, comma == std::string::npos ? comma : comma - begin);
                if (item.empty() || item == code || !courses_.count(item))
                    throw InvalidCourseException("Anti-requisite must be an existing different course");
                antiRequisites.push_back(item);
                if (comma == std::string::npos) break;
                begin = comma + 1;
            }
        } else throw ParseException("Unknown COURSE option: " + arguments[i]);
    }
    std::shared_ptr<const Course> created;
    if (arguments[1] == "REGULAR") created = std::make_shared<RegularCourse>(code, credits, category, prerequisites, antiRequisites);
    else if (arguments[1] == "SU") created = std::make_shared<SuCourse>(code, credits, category, prerequisites, antiRequisites);
    else if (arguments[1] == "THESIS") created = std::make_shared<ThesisCourse>(code, credits, category, prerequisites, antiRequisites);
    else throw ParseException("Unknown course type: " + arguments[1]);
    courses_.emplace(code, std::move(created));
    courseAdded_ = true;
}

void Registrar::addStudent(const std::vector<std::string>& arguments) {
    if (arguments.size() != 2) throw ParseException("STUDENT requires roll and one-token name");
    if (students_.count(arguments[0])) throw DuplicateEntityException("Student already exists: " + arguments[0]);
    students_.emplace(std::piecewise_construct, std::forward_as_tuple(arguments[0]),
                      std::forward_as_tuple(arguments[0], arguments[1]));
}
Student& Registrar::student(const std::string& roll) {
    auto found = students_.find(roll);
    if (found == students_.end()) throw UnknownStudentException("Unknown student: " + roll);
    return found->second;
}
const Student& Registrar::student(const std::string& roll) const {
    auto found = students_.find(roll);
    if (found == students_.end()) throw UnknownStudentException("Unknown student: " + roll);
    return found->second;
}
std::shared_ptr<const Course> Registrar::course(const std::string& code) const {
    auto found = courses_.find(code);
    if (found == courses_.end()) throw UnknownCourseException("Unknown course: " + code);
    return found->second;
}
void Registrar::registerCourse(const std::vector<std::string>& arguments) {
    if (arguments.size() != 3) throw ParseException("REGISTER requires roll, course and term");
    Student& target = student(arguments[0]);
    auto selected = course(arguments[1]);
    Term term = Term::parse(arguments[2]);
    target.addAttempt(Attempt(selected, term));
    if (selected->type() == CourseType::Thesis) {
        theses_.emplace(thesisKey(arguments[0], arguments[1], term), ThesisRecord(term));
    }
}
void Registrar::submitGrade(const std::vector<std::string>& arguments) {
    if (arguments.size() != 4) throw ParseException("GRADE requires roll, course, term and symbol");
    Student& target = student(arguments[0]);
    auto selected = course(arguments[1]);
    Term term = Term::parse(arguments[2]);
    Attempt* attempt = target.findAttempt(arguments[1], term);
    if (!attempt) throw NotRegisteredException("No registration for course and term");
    Grade grade = Grade::fromSymbol(arguments[3]);
    if (selected->type() == CourseType::Thesis) {
        auto record = theses_.find(thesisKey(arguments[0], arguments[1], term));
        if (record == theses_.end()) throw NotRegisteredException("Thesis record not found");
        record->second.submitProgress(term, grade);
        return;
    }
    attempt->addGrade(grade);
}
std::string Registrar::gpa(const std::string& roll) const {
    const Student& target = student(roll);
    std::int64_t numerator = 0;
    std::int64_t denominator = 0;
    for (const auto& item : courses_) {
        const Attempt* attempt = nullptr;
        for (const auto& candidate : target.attempts()) {
            if (candidate.course().code() != item.first) continue;
            if (candidate.course().type() == CourseType::Thesis) {
                auto record = theses_.find(thesisKey(roll, item.first, candidate.term()));
                if (record == theses_.end() || !record->second.finalGrade()) continue;
                if (!attempt || attempt->term() < candidate.term()) attempt = &candidate;
            } else if (candidate.hasFinalGrade()) {
                if (!attempt || attempt->term() < candidate.term()) attempt = &candidate;
            }
        }
        if (!attempt) continue;
        const Grade* final = attempt->finalGrade();
        if (attempt->course().type() == CourseType::Thesis) {
            auto record = theses_.find(thesisKey(roll, item.first, attempt->term()));
            if (record != theses_.end() && record->second.finalGrade()) final = &*record->second.finalGrade();
        }
        if (!final || !attempt->course().countsInGpa(*final)) continue;
        numerator += static_cast<std::int64_t>(attempt->course().credits()) * final->points();
        denominator += attempt->course().credits();
    }
    if (denominator == 0) throw NoGpaDataException("No GPA-eligible course data");
    const std::int64_t hundredths = (200 * numerator + denominator) / (2 * denominator);
    std::ostringstream output;
    output << "GPA " << roll << ' ' << hundredths / 100 << '.' << std::setw(2)
           << std::setfill('0') << hundredths % 100;
    return output.str();
}


void Registrar::convertThesis(const std::vector<std::string>& arguments) {
    if (arguments.size() != 3) throw ParseException("CONVERT requires roll, thesis and letter");
    Student& target = student(arguments[0]);
    auto selected = course(arguments[1]);
    if (selected->type() != CourseType::Thesis)
        throw GradeTypeMismatchException("CONVERT is only valid for thesis courses");
    const Attempt* latest = nullptr;
    for (const auto& attempt : target.attempts()) {
        if (attempt.course().code() == arguments[1] &&
            (!latest || latest->term() < attempt.term())) latest = &attempt;
    }
    if (!latest) throw NotRegisteredException("Thesis is not registered");
    auto record = theses_.find(thesisKey(arguments[0], arguments[1], latest->term()));
    if (record == theses_.end()) throw NotRegisteredException("Thesis record not found");
    Grade letter = Grade::fromSymbol(arguments[2]);
    record->second.convert(letter);
}

std::string Registrar::average(const std::string& roll) const {
    std::string value = gpa(roll);
    const std::size_t pos = value.find_last_of(' ');
    const std::string number = value.substr(pos + 1);
    const std::size_t dot = number.find('.');
    const int hundredths = parseInteger(number.substr(0, dot)) * 100 +
                           parseInteger(number.substr(dot + 1));
    std::string grade;
    if (hundredths >= 950) grade = "A";
    else if (hundredths >= 850) grade = "A-";
    else if (hundredths >= 750) grade = "B";
    else if (hundredths >= 650) grade = "B-";
    else if (hundredths >= 550) grade = "C";
    else if (hundredths >= 450) grade = "C-";
    else if (hundredths >= 350) grade = "D";
    else if (hundredths >= 100) grade = "E";
    else grade = "F";
    return "AVG " + roll + " " + grade;
}

std::string Registrar::eligible(const std::vector<std::string>& arguments) const {
    if (arguments.size() != 3) throw ParseException("ELIGIBLE requires roll, course and term");
    const Student& target = student(arguments[0]);
    auto selected = course(arguments[1]);
    Term term = Term::parse(arguments[2]);
    std::string failure;
    const Attempt* counted = target.countingAttempt(arguments[1]);
    if (counted && counted->course().earnsCredits(*counted->finalGrade())) failure = "E2";
    else if (target.hasOpenAttempt(arguments[1])) failure = "E3";
    else {
        for (const auto& pre : selected->prerequisites()) {
            const Attempt* passed = target.countingAttempt(pre.courseCode);
            if (!passed || !passed->finalGrade() ||
                !passed->course().earnsCredits(*passed->finalGrade())) {
                failure = "E4";
                break;
            }
            const Grade required = Grade::fromSymbol(pre.minimumGrade);
            if (passed->finalGrade()->points() < required.points()) {
                failure = "E4";
                break;
            }
        }
    }
    if (failure.empty()) {
        for (const auto& anti : selected->antiRequisites()) {
            const Attempt* passed = target.countingAttempt(anti);
            if (passed && passed->finalGrade() &&
                passed->course().earnsCredits(*passed->finalGrade())) {
                failure = "E5";
                break;
            }
        }
    }
    if (failure.empty()) {
        int load = 0;
        for (const auto& attempt : target.attempts()) {
            if (attempt.term() == term) load += attempt.course().credits();
        }
        if (load + selected->credits() > rules_.maximumLoad) failure = "E6";
    }
    if (failure.empty() && selected->type() == CourseType::Thesis) {
        int earned = 0;
        for (const auto& courseItem : courses_) {
            const Attempt* attempt = target.countingAttempt(courseItem.first);
            if (attempt && attempt->finalGrade() &&
                attempt->course().earnsCredits(*attempt->finalGrade())) earned += attempt->course().credits();
        }
        if (earned < rules_.thesisMinimumCredits) failure = "E7";
        else {
            try {
                const std::string score = gpa(arguments[0]);
                const std::size_t dot = score.find_last_of(' ');
                const std::string number = score.substr(dot + 1);
                const std::size_t point = number.find('.');
                const int hundredths = parseInteger(number.substr(0, point)) * 100 +
                                       parseInteger(number.substr(point + 1));
                if (hundredths < rules_.thesisMinimumGpaHundredths) failure = "E7";
            } catch (const NoGpaDataException&) {
                failure = "E7";
            }
        }
        for (const auto& entry : theses_) {
            if (entry.first.rfind(arguments[0] + "|", 0) == 0 &&
                entry.second.state() != ThesisState::Final &&
                entry.second.state() != ThesisState::Terminated) failure = "E7";
        }
    }
    return "ELIGIBLE " + arguments[0] + " " + arguments[1] +
           (failure.empty() ? " YES" : " NO " + failure);
}

std::string Registrar::graduation(const std::string& roll) const {
    const Student& target = student(roll);
    std::vector<std::string> failed;
    int earned = 0;
    int elective = 0;
    bool corePassed = true;
    bool mandatoryPassed = true;
    bool thesisPassed = false;
    bool pending = false;
    for (const auto& item : courses_) {
        const Attempt* attempt = target.countingAttempt(item.first);
        const Grade* grade = attempt ? attempt->finalGrade() : nullptr;
        if (attempt && attempt->course().type() == CourseType::Thesis) {
            auto record = theses_.find(thesisKey(roll, item.first, attempt->term()));
            if (record != theses_.end() && record->second.finalGrade()) grade = &*record->second.finalGrade();
            else grade = nullptr;
            if (record != theses_.end() && record->second.state() != ThesisState::Final &&
                record->second.state() != ThesisState::Terminated) pending = true;
            if (grade && grade->points() >= Grade::fromSymbol(rules_.thesisMinimumGrade).points()) thesisPassed = true;
        } else if (attempt && attempt->hasOpenRegistration()) pending = true;
        if (grade && attempt->course().earnsCredits(*grade)) {
            earned += attempt->course().credits();
            if (attempt->course().category() == CourseCategory::Elective) elective += attempt->course().credits();
        }
        if (item.second->category() == CourseCategory::Core &&
            (!grade || !item.second->earnsCredits(*grade))) corePassed = false;
        if (item.second->category() == CourseCategory::MandatorySu &&
            (!grade || grade->symbol() != "S")) mandatoryPassed = false;
    }
    if (earned < rules_.totalCredits) failed.push_back("R1");
    if (!corePassed) failed.push_back("R2");
    if (elective < rules_.electiveCredits) failed.push_back("R3");
    if (!mandatoryPassed) failed.push_back("R4");
    if (!thesisPassed) failed.push_back("R5");
    bool gpaPassed = false;
    try {
        const std::string score = gpa(roll);
        const std::size_t pos = score.find_last_of(' ');
        const std::string number = score.substr(pos + 1);
        const std::size_t dot = number.find('.');
        const int hundredths = parseInteger(number.substr(0, dot)) * 100 +
                               parseInteger(number.substr(dot + 1));
        gpaPassed = hundredths >= rules_.minimumGpaHundredths;
    } catch (const NoGpaDataException&) {}
    if (!gpaPassed) failed.push_back("R6");
    if (pending) failed.push_back("R7");
    if (failed.empty()) return "GRAD " + roll + " YES";
    std::ostringstream output;
    output << "GRAD " << roll << " NO ";
    for (std::size_t i = 0; i < failed.size(); ++i) {
        if (i) output << ',';
        output << failed[i];
    }
    return output.str();
}


std::string Registrar::transcript(const std::string& roll) const {
    const Student& target = student(roll);
    std::ostringstream output;
    output << "TRANSCRIPT " << roll << " " << target.name();
    for (const auto& attempt : target.attempts()) {
        output << "\n" << attempt.course().code() << " " << attempt.term().toString();
        if (attempt.course().type() == CourseType::Thesis) {
            auto found = theses_.find(thesisKey(roll, attempt.course().code(), attempt.term()));
            if (found == theses_.end()) {
                output << " THESIS UNKNOWN";
                continue;
            }
            const ThesisRecord& record = found->second;
            output << " THESIS ";
            switch (record.state()) {
                case ThesisState::Registered: output << "REGISTERED"; break;
                case ThesisState::InProgress: output << "IN_PROGRESS"; break;
                case ThesisState::AtRisk: output << "AT_RISK"; break;
                case ThesisState::Terminated: output << "TERMINATED"; break;
                case ThesisState::Final: output << "FINAL"; break;
            }
            for (const auto& progress : record.progressHistory())
                output << " " << progress.term.toString() << ":" << progress.grade.symbol();
            if (record.finalGrade()) output << " FINAL_GRADE:" << record.finalGrade()->symbol();
        } else {
            const Grade* grade = attempt.latestGrade();
            output << " " << (grade ? grade->symbol() : "PENDING");
        }
    }
    return output.str();
}
