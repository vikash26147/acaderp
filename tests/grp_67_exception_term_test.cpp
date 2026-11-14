// Group 67

#include "exceptions/grp_67_ErpException.h"
#include "utils/grp_67_Term.h"
#include <cassert>

template<class F> bool throws(F f, const char* code) {
    try { f(); } catch (const ErpException& e) { return e.code() == code; }
    return false;
}
int main() {
    auto a = Term::parse("2024-1"), b = Term::parse("2024-3"), c = Term::parse("2025-1");
    assert(a.toString() == "2024-1" && a < b && b < c && a <= a && c > b && a != b);
    assert(throws([] { Term::parse("2024-4"); }, "E_PARSE"));
    assert(throws([] { Term::parse("24-1"); }, "E_PARSE"));
    assert(throws([] { Term::parse("2024-x"); }, "E_PARSE"));
    assert(throws([] { throw UnknownCourseException("x"); }, "E_UNKNOWN_COURSE"));
    assert(throws([] { throw DuplicateEntityException("x"); }, "E_DUPLICATE"));
}
