# AcadERP – Academic Records & Graduation Audit System

## C01: Project Skeleton

This snapshot establishes the directory layout, C++17 build, command-line entry point, and smoke-test runner. Domain commands are intentionally not implemented in C01.

## Requirements

- GNU Make
- `g++` with C++17 support
- Bash for `scripts/run_tests.sh`

## Build

```bash
make clean
make
```

The executable is `acaderp` on Linux/macOS and `acaderp.exe` on Windows.

## Run

```bash
./acaderp < input.txt
```

C01 reads standard input line by line and exits normally. Command parsing and business behaviour are introduced in later commits.

## Tests

```bash
chmod +x scripts/run_tests.sh
./scripts/run_tests.sh
```

The C01 smoke test checks that the skeleton builds and accepts blank/comment-only input.

## Planned architecture

- `include/`: public class declarations (`.h` only).
- `src/`: implementations (`.cpp` only).
- `tests/`: only compact C++ test source files; each file groups normal and edge-case checks.
- `docs/`: architecture and design documentation.
- `scripts/`: test and development scripts.

## Assumptions

- C01 is an infrastructure-only snapshot; non-empty commands have no semantics yet.
- The required command-line interface will be implemented incrementally without changing the prescribed output format.
- The shell test runner targets Linux environments, as required by the submission instructions. The Makefile supports GNU Make on Windows as well as Linux.

## Performance

The skeleton performs a single pass over standard input and uses constant auxiliary memory. Domain data structures and the required scalability analysis will be added in later milestones.
