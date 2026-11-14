// Group 67

#include "exceptions/grp_67_ErpException.h"
#include "model/grp_67_Grade.h"
#include "model/grp_67_RegularCourse.h"
#include "model/grp_67_SuCourse.h"
#include "model/grp_67_ThesisCourse.h"
#include <cassert>

template<class F> bool throws(F f, const char* code) {
    try { f(); } catch (const ErpException& e) { return e.code() == code; }
    return false;
}
int main() {
    auto A=Grade::fromSymbol("A"), D=Grade::fromSymbol("D"), E=Grade::fromSymbol("E");
    auto I=Grade::fromSymbol("I"), S=Grade::fromSymbol("S"), X=Grade::fromSymbol("X");
    assert(A.points()==10 && D.points()==4 && E.points()==2);
    assert(A.isPass() && D.isPass() && !E.isPass() && !I.isFinal() && S.isPass() && !X.isPass());
    assert(throws([] { Grade::fromSymbol("A+"); }, "E_GRADE_SYMBOL"));
    RegularCourse r("CS101",4,CourseCategory::Core);
    assert(r.type()==CourseType::Regular && r.countsInGpa(A) && r.earnsCredits(D) && !r.earnsCredits(E));
    assert(throws([&]{r.validateGrade(S);},"E_GRADE_TYPE"));
    SuCourse s("NSS",0,CourseCategory::MandatorySu);
    assert(!s.countsInGpa(S) && s.earnsCredits(S) && !s.earnsCredits(X));
    assert(throws([&]{s.validateGrade(A);},"E_GRADE_TYPE"));
    ThesisCourse t("THESIS",8,CourseCategory::Core);
    t.validateGrade(S); t.validateGrade(X);
    assert(!t.countsInGpa(S) && !t.earnsCredits(S) && t.countsInGpa(A) && t.earnsCredits(D) && !t.earnsCredits(E));
    assert(throws([&]{t.validateGrade(A);},"E_GRADE_TYPE"));
    assert(throws([]{ RegularCourse bad("BAD",0,CourseCategory::Core); },"E_COURSE_DEF"));
}
