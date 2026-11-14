// Group 67
#pragma once
#include "core/grp_67_ProgramRules.h"
#include "model/grp_67_Course.h"
#include "model/grp_67_Student.h"
#include "model/grp_67_ThesisRecord.h"
#include <map>
#include <memory>
#include <string>
#include <vector>

class Registrar {
public:
    void configure(const std::vector<std::string>& arguments);
    void addCourse(const std::vector<std::string>& arguments);
    void addStudent(const std::vector<std::string>& arguments);
    void registerCourse(const std::vector<std::string>& arguments);
    void submitGrade(const std::vector<std::string>& arguments);
    std::string gpa(const std::string& roll) const;
    void convertThesis(const std::vector<std::string>& arguments);
    std::string average(const std::string& roll) const;
    std::string eligible(const std::vector<std::string>& arguments) const;
    std::string graduation(const std::string& roll) const;
    std::string transcript(const std::string& roll) const;
private:
    ProgramRules rules_;
    bool courseAdded_ = false;
    std::map<std::string, std::shared_ptr<const Course>> courses_;
    std::map<std::string, Student> students_;
    std::map<std::string, ThesisRecord> theses_;
    Student& student(const std::string& roll);
    const Student& student(const std::string& roll) const;
    std::shared_ptr<const Course> course(const std::string& code) const;
    static std::string thesisKey(const std::string& roll, const std::string& code, const Term& term);
};
