// Group 67

#include "exceptions/grp_67_ErpException.h"
#include "services/grp_67_Registrar.h"
#include <cassert>
#include <string>
#include <vector>

template<class F> bool throwsCode(F action, const std::string& code) {
    try { action(); } catch (const ErpException& error) { return error.code() == code; }
    return false;
}

int main() {
    Registrar registrar;
    registrar.configure({"total=20", "elective=3", "mingpa=5.00", "thesis_min_grade=C",
                         "thesis_min_credits=10", "thesis_min_gpa=6.00", "maxload=12"});
    registrar.addCourse({"CS101", "REGULAR", "4", "CORE"});
    registrar.addCourse({"CS102", "REGULAR", "4", "CORE", "PRE=CS101:C"});
    registrar.addCourse({"NSS", "SU", "0", "MANDATORY_SU"});
    registrar.addStudent({"2023CS01", "Asha"});
    assert(throwsCode([&] { registrar.addStudent({"2023CS01", "Asha"}); }, "E_DUPLICATE"));
    assert(throwsCode([&] { registrar.registerCourse({"missing", "CS101", "2024-1"}); }, "E_UNKNOWN_STUDENT"));
    assert(throwsCode([&] { registrar.registerCourse({"2023CS01", "MISSING", "2024-1"}); }, "E_UNKNOWN_COURSE"));
    registrar.registerCourse({"2023CS01", "CS101", "2024-1"});
    assert(throwsCode([&] { registrar.submitGrade({"2023CS01", "CS101", "2024-2", "A"}); }, "E_NOT_REGISTERED"));
    registrar.submitGrade({"2023CS01", "CS101", "2024-1", "A"});
    assert(registrar.gpa("2023CS01") == "GPA 2023CS01 10.00");
    registrar.registerCourse({"2023CS01", "CS102", "2024-2"});
    registrar.submitGrade({"2023CS01", "CS102", "2024-2", "B-"});
    assert(registrar.gpa("2023CS01") == "GPA 2023CS01 8.50");
    assert(throwsCode([&] { registrar.submitGrade({"2023CS01", "CS102", "2024-2", "A"}); }, "E_GRADE_FINAL"));
    assert(throwsCode([&] { registrar.submitGrade({"2023CS01", "CS101", "2024-1", "S"}); }, "E_GRADE_TYPE"));
    assert(throwsCode([&] { registrar.gpa("unknown"); }, "E_UNKNOWN_STUDENT"));
    registrar.addCourse({"TH501", "THESIS", "8", "CORE"});
    registrar.registerCourse({"2023CS01", "TH501", "2025-1"});
    registrar.submitGrade({"2023CS01", "TH501", "2025-1", "S"});
    registrar.convertThesis({"2023CS01", "TH501", "A"});
    assert(registrar.gpa("2023CS01") == "GPA 2023CS01 9.25");
    assert(registrar.average("2023CS01") == "AVG 2023CS01 A-");
    assert(registrar.graduation("2023CS01").rfind("GRAD 2023CS01 NO ", 0) == 0);
    const std::string transcript = registrar.transcript("2023CS01");
    assert(transcript.find("TRANSCRIPT 2023CS01 Asha") == 0);
    assert(transcript.find("TH501 2025-1 THESIS FINAL") != std::string::npos);
    assert(transcript.find("FINAL_GRADE:A") != std::string::npos);
}
