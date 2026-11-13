#include "services/Registrar.h"
#include "exceptions/ErpException.h"
#include "model/Attempt.h"
#include "model/Grade.h"
#include "model/RegularCourse.h"
#include "model/SuCourse.h"
#include "model/ThesisCourse.h"
#include "utils/Term.h"
#include <cstdint>
#include <iomanip>
#include <sstream>
#include <tuple>
#include <utility>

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
    target.addAttempt(Attempt(std::move(selected), term));
}
void Registrar::submitGrade(const std::vector<std::string>& arguments) {
    if (arguments.size() != 4) throw ParseException("GRADE requires roll, course, term and symbol");
    Student& target = student(arguments[0]);
    auto selected = course(arguments[1]);
    Term term = Term::parse(arguments[2]);
    Attempt* attempt = target.findAttempt(arguments[1], term);
    if (!attempt) throw NotRegisteredException("No registration for course and term");
    if (selected->type() == CourseType::Thesis)
        throw GradeTypeMismatchException("Thesis progress support is introduced in the next milestone");
    attempt->addGrade(Grade::fromSymbol(arguments[3]));
}
std::string Registrar::gpa(const std::string& roll) const {
    const Student& target = student(roll);
    std::int64_t numerator = 0;
    std::int64_t denominator = 0;
    for (const auto& item : courses_) {
        const Attempt* attempt = target.countingAttempt(item.first);
        if (!attempt || !attempt->finalGrade() || attempt->course().type() != CourseType::Regular) continue;
        numerator += static_cast<std::int64_t>(attempt->course().credits()) * attempt->finalGrade()->points();
        denominator += attempt->course().credits();
    }
    if (denominator == 0) throw NoGpaDataException("No GPA-eligible course data");
    const std::int64_t hundredths = (200 * numerator + denominator) / (2 * denominator);
    std::ostringstream output;
    output << "GPA " << roll << ' ' << hundredths / 100 << '.' << std::setw(2)
           << std::setfill('0') << hundredths % 100;
    return output.str();
}
