<!-- group-67 -->
# AcadERP – Academic Records & Graduation Audit System

Group 67 – Vikash Kumar (MT26147), Sangram Wable (MT26086)

C++17 command-line system: it reads commands from standard input (`PROGRAM`, `COURSE`,
`STUDENT`, `REGISTER`, `GRADE`, `CONVERT`, `GPA`, `AVG`, `ELIGIBLE`, `GRAD`, `TRANSCRIPT`)
and prints one result line per query. A failing command prints `ERROR <line> <code>`
(the human-readable message goes to stderr) and leaves all state unchanged.

## Build and run

```bash
make                       # builds ./acaderp with -std=c++17 -Wall -Wextra -pedantic -Werror
./acaderp < tests/T01.in
./run_tests.sh             # builds, runs every tests/Tnn.in, diffs with Tnn.out, prints "Passed X / Y"
make test                  # C++ unit tests first, then ./run_tests.sh
make clean
```

Needs GNU make, `g++` (C++17) and bash.

## Layout

```
include/ , src/    headers and sources, one sub-folder per layer
  exceptions/      ErpException hierarchy
  utils/           Term (year-semester value type)
  model/           Grade, Course (+Regular/Su/Thesis), Attempt, Student, ThesisRecord, CourseMaterial
  core/            ProgramRules (PROGRAM settings)
  parser/          CommandParser (tokenising, comments, CRLF)
  services/        Registrar (facade: commands, rule engine, GPA, graduation, transcript)
tests/             grp_67_*_test.cpp (C++ unit tests) and T01..T13 .in/.out (integration tests)
run_tests.sh       integration test runner
```

## Design summary

- **Course hierarchy.** `Course` is abstract with the pure virtuals `validateGrade`, `countsInGpa`
  and `earnsCredits`; `RegularCourse`, `SuCourse` and `ThesisCourse` override them. Two further
  virtuals with a default (`allowsImprovement`, `spansMultipleTerms`) let the courses decide
  whether a grade can be improved and whether grades arrive over several terms, so there are
  no `switch`es on the course type in the rule code.
- **Grade** is an immutable value object created only through `Grade::fromSymbol`, which throws
  `InvalidGradeSymbolException`.
- **Attempt** is one registration of one student in one course and term. It keeps the grade
  history (`I` followed by a final grade). A thesis attempt additionally owns its
  **ThesisRecord** state machine (REGISTERED -> IN_PROGRESS <-> AT_RISK -> TERMINATED, and
  IN_PROGRESS -> FINAL by `CONVERT`), so thesis state is encapsulated in `Attempt` and not
  kept in the registrar. `Attempt::addGrade` validates the symbol with the course first and then
  either appends to the grade history or forwards to the thesis record.
- **Student** owns its attempts and answers "which attempt counts for this course?"
  (`countingAttempt`, `countingAttempts`).
- **Registrar** is the facade. `eligibilityFailure()` is the single implementation of E2..E7: both
  `ELIGIBLE` (prints the code) and `REGISTER` (throws the matching exception) call it, so the
  two can never disagree.
- **Exceptions.** `ErpException` carries the code; subclasses group them (`InputException`,
  `EntityException`, `GradeException`, `RegistrationException`, `ComputationException`) with one
  concrete class per code. `main` prints `ERROR <line> <code>` for any `ErpException`, and an outer
  `catch (...)` stops anything unexpected with exit code 2.
- **Error safety.** Every command validates everything before it changes anything
  (`REGISTER` checks the rules before `addAttempt`; `PROGRAM` is applied to a copy first), so a
  failed command leaves the state unchanged.
- **GPA** uses integer arithmetic only: `hundredths = (200*n + d) / (2*d)` (round half up),
  where `n` = sum of credits x points and `d` = sum of credits. No `float`/`double` anywhere.
- **CourseMaterial** is an abstract base with `clone()`; `CourseMaterialCollection` copies
  deeply (copy constructor and assignment clone every item), so another instructor's copy can be
  edited without touching the original.

## Assumptions

Rules the specification left open, as implemented:

1. **Line numbers.** `ERROR n` counts every input line from 1, including comments and blank lines.
   Lines starting with `#` (after optional spaces) and blank lines are ignored; `\r\n` is accepted.
2. **GRADE check order:** student, course, term format, registration, symbol, then course/state
   rules. A regular or SU attempt is graded in its own term.
3. **Thesis grading.** A thesis is registered once; `GRADE` then finds the latest registration of
   that course, whatever term is given, and records a progress grade for that term. A letter
   grade gives `E_GRADE_TYPE` before anything else. A second progress grade for the same term gives
   `E_GRADE_FINAL`; a term before the registration term or before the last progress term gives
   `E_THESIS_TRANSITION`. After `TERMINATED` it is `E_THESIS_TERMINATED`, after `FINAL`
   `E_GRADE_FINAL`.
4. **Thesis states.** `X` -> AT_RISK; a second consecutive `X` -> TERMINATED; an `S` resets the
   count and gives IN_PROGRESS. `CONVERT` is allowed only from IN_PROGRESS (otherwise
   `E_THESIS_TRANSITION`) and needs a letter grade (`S`, `X`, `I` give `E_GRADE_TYPE`).
5. **Which attempt counts.** For each course the final grade of the latest-term attempt counts,
   even if it is lower than an earlier one. A thesis counts only after `CONVERT`; progress grades
   `S`/`X` never count for GPA or credits. `I` is not final, so it counts for nothing.
6. **Grade improvement.** A *regular* course passed with `C-` or `D` may be registered once more;
   the registration marks the improvement as used. After that a pass gives `E2`/`E_ALREADY_PASSED`.
   A failed course (`E`, `F`) can be repeated any number of times.
7. **Rule order E2..E7** (first failing rule wins): E2 already passed, E3 an open registration for
   the course exists, E4 prerequisite missing or below its minimum grade, E5 an anti-requisite
   already passed, E6 credits of all registrations in that term plus the course exceed
   `maxload` (a thesis counts in its registration term), E7 thesis gate: earned credits below
   `thesis_min_credits`, GPA below `thesis_min_gpa` (or no GPA data), or another thesis still open.
   `REGISTER` throws `E_ALREADY_PASSED`, `E_DUP_REG`, `E_PREREQ`, `E_ANTIREQ`, `E_CREDIT_LIMIT`,
   `E_THESIS_NOT_ALLOWED` respectively (the same rule order).
8. **Prerequisite default minimum grade:** `D` for a regular course, `S` for an SU course. `S`
   is allowed only for an SU prerequisite and a letter only for a regular one.
9. **Graduation.** R1 earned credits < `total`; R2 a CORE course not passed; R3 elective credits
   < `elective`; R4 a MANDATORY_SU course without `S`; R5 no thesis passed with at least
   `thesis_min_grade`; R6 GPA < `mingpa` (or no GPA data); R7 a regular/SU registration still open
   (no grade or only `I`). A thesis that is still in progress does not trigger R7.
10. **PROGRAM / COURSE parsing.** `PROGRAM` must come before the first `COURSE` (else `E_PARSE`);
    `mingpa` and `thesis_min_gpa` need exactly two decimals; an unknown key is `E_PARSE`.
    Credits are 1..24 for REGULAR and THESIS and 0..24 for SU. `PRE=`/`ANTI=` must name an
    existing, different, earlier course. A duplicate STUDENT or COURSE is `E_DUPLICATE`; a student
    name is one token.
11. **AVG** maps the GPA (in hundredths) to a letter: >= 9.50 A, 8.50 A-, 7.50 B, 6.50 B-, 5.50 C,
    4.50 C-, 3.50 D, 1.00 E, otherwise F.
12. The `E_NO_GPA` error is printed for `GPA`/`AVG` when the student has no GPA-counting course.

## TRANSCRIPT format

```
TRANSCRIPT <roll> <name>
<course> <term> <latest grade | PENDING>
<course> <term> THESIS <STATE> <term>:<S|X> ... [FINAL_GRADE:<letter>]
```

One line per attempt in registration order. Example:

```
TRANSCRIPT S1 Asha
CS101 2024-1 A
CS102 2024-1 C
NSS 2024-1 S
TH1 2025-1 THESIS FINAL 2025-1:S 2025-2:X 2025-3:S FINAL_GRADE:B
```

## Tests

`tests/T01..T12` cover grade submission, GPA rounding, the thesis lifecycle, eligibility,
registration rules, repeats/improvement, graduation and malformed input; `T13` is the sample from the specification. The C++ unit tests
(`make unit`) check the model classes, the parser and the registrar directly. Both run with
`make test`.

## Performance

3000 students in one hour is about one student per 1.2 s. Even at 50 commands per student that is
roughly 40 commands per second, which a single thread handles easily; the program is I/O bound.

- **Lookups.** Students and courses are in `std::map`, so finding one costs O(log S) or O(log C).
  `unordered_map` would give O(1) average if the numbers grow much larger.
- **Per-student work.** A student has A attempts (tens, not thousands). `GPA`, `AVG` and `GRAD`
  build the counting attempts in one pass, O(A log C). `ELIGIBLE` and `REGISTER` scan the
  attempts once per prerequisite, anti-requisite and for the load check, O(A) each. No command
  depends on the total number of students except the map lookup.
- **Memory.** A course is stored once and shared by `shared_ptr` from every `Attempt`, so memory
  grows with the number of attempts only. Attempts sit in a `std::vector` per student, which keeps
  them contiguous and cache friendly.
- **I/O.** Output uses `'\n'` rather than `std::endl`, and `std::ios::sync_with_stdio(false)` is set,
  so there is no flush per line.
- **If the load grew further:** cache each student's counting attempts in an
  `unordered_map<course code, Attempt*>` that is updated on every grade, which would make
  `GPA` and `ELIGIBLE` O(1) per course; process independent students on separate threads (state is
  per student, only the registrar maps are shared); and give `Attempt` objects a pool or arena
  allocator to reduce allocation cost when students are added and removed in bulk.
