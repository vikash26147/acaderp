// Group 67

#include "exceptions/grp_67_ErpException.h"
#include "model/grp_67_CourseMaterial.h"
#include "model/grp_67_ThesisRecord.h"
#include <cassert>
#include <memory>
#include <string>
#include <utility>

template<class F> bool throws(F f, const char* code) {
    try { f(); } catch (const ErpException& e) { return e.code() == code; }
    return false;
}
class Note final : public CourseMaterial {
public:
    explicit Note(std::string s): value(std::move(s)) {}
    std::unique_ptr<CourseMaterial> clone() const override { return std::make_unique<Note>(*this); }
    std::string value;
};
int main() {
    auto start=Term::parse("2024-1");
    ThesisRecord th(start);
    assert(th.state()==ThesisState::Registered && !th.finalGrade());
    assert(throws([&]{th.convert(Grade::fromSymbol("A"));},"E_THESIS_TRANSITION"));
    th.submitProgress(start,Grade::fromSymbol("S"));
    assert(th.state()==ThesisState::InProgress);
    assert(throws([&]{th.submitProgress(start,Grade::fromSymbol("S"));},"E_THESIS_TRANSITION"));
    th.submitProgress(Term::parse("2024-2"),Grade::fromSymbol("X"));
    assert(th.state()==ThesisState::AtRisk);
    assert(throws([&]{th.convert(Grade::fromSymbol("B"));},"E_THESIS_TRANSITION"));
    th.submitProgress(Term::parse("2025-1"),Grade::fromSymbol("S"));
    th.convert(Grade::fromSymbol("D"));
    assert(th.state()==ThesisState::Final && th.finalGrade()->symbol()=="D");
    assert(throws([&]{th.submitProgress(Term::parse("2025-2"),Grade::fromSymbol("S"));},"E_GRADE_FINAL"));
    assert(throws([&]{th.convert(Grade::fromSymbol("A"));},"E_GRADE_FINAL"));
    ThesisRecord failed(start);
    failed.submitProgress(start,Grade::fromSymbol("X"));
    failed.submitProgress(Term::parse("2024-2"),Grade::fromSymbol("X"));
    assert(failed.state()==ThesisState::Terminated);
    assert(throws([&]{failed.submitProgress(Term::parse("2025-1"),Grade::fromSymbol("S"));},"E_THESIS_TERMINATED"));
    ThesisRecord invalid(start);
    invalid.submitProgress(start,Grade::fromSymbol("S"));
    assert(throws([&]{invalid.convert(Grade::fromSymbol("I"));},"E_GRADE_TYPE"));
    assert(throws([&]{ThesisRecord x(start); x.submitProgress(Term::parse("2023-3"),Grade::fromSymbol("S"));},"E_THESIS_TRANSITION"));
    Note n("first"); CourseMaterialCollection original; original.add(n);
    CourseMaterialCollection copy(original);
    assert(copy.size()==1 && dynamic_cast<const Note&>(copy.at(0)).value=="first");
    n.value="changed"; original=CourseMaterialCollection(); original.add(n);
    assert(dynamic_cast<const Note&>(copy.at(0)).value=="first");
    CourseMaterialCollection assigned; assigned=copy;
    assert(dynamic_cast<const Note&>(assigned.at(0)).value=="first");
}
