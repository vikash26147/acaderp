// Group 67

#include "exceptions/grp_67_ErpException.h"
#include "model/grp_67_Attempt.h"
#include "model/grp_67_RegularCourse.h"
#include "model/grp_67_Student.h"
#include "model/grp_67_SuCourse.h"
#include "model/grp_67_ThesisCourse.h"
#include <cassert>
#include <memory>
#include <utility>

template<class F> bool throws(F f, const char* code) {
    try { f(); } catch (const ErpException& e) { return e.code() == code; }
    return false;
}
int main() {
    auto r=std::make_shared<RegularCourse>("CS101",4,CourseCategory::Core);
    auto s=std::make_shared<SuCourse>("NSS",0,CourseCategory::MandatorySu);
    auto t=std::make_shared<ThesisCourse>("THESIS",8,CourseCategory::Core);
    Student st("R1","Asha");
    Attempt a(r,Term::parse("2024-1"));
    assert(a.hasOpenRegistration() && !a.latestGrade());
    a.addGrade(Grade::fromSymbol("I"));
    assert(a.hasOpenRegistration() && !a.hasFinalGrade());
    a.addGrade(Grade::fromSymbol("B"));
    assert(!a.hasOpenRegistration() && a.finalGrade()->symbol()=="B");
    assert(throws([&]{a.addGrade(Grade::fromSymbol("A"));},"E_GRADE_FINAL"));
    st.addAttempt(std::move(a));
    assert(st.findAttempt("CS101",Term::parse("2024-1")) && st.countingAttempt("CS101"));
    assert(throws([&]{st.addAttempt(Attempt(r,Term::parse("2024-1")));},"E_DUP_REG"));
    Attempt repeat(r,Term::parse("2024-2")); repeat.addGrade(Grade::fromSymbol("F"));
    st.addAttempt(std::move(repeat));
    assert(st.countingAttempt("CS101")->finalGrade()->symbol()=="F");
    Attempt su(s,Term::parse("2024-1")); su.addGrade(Grade::fromSymbol("S")); st.addAttempt(std::move(su));
    assert(st.countingAttempt("NSS")->finalGrade()->symbol()=="S");
    st.addAttempt(Attempt(t,Term::parse("2024-1")));
    assert(!st.countingAttempt("THESIS") && st.hasOpenAttempt("THESIS"));
    st.markImprovementUsed("CS101");
    assert(st.improvementUsed("CS101"));
    assert(throws([&]{st.markImprovementUsed("CS101");},"E_ALREADY_PASSED"));
}
