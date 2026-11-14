
CXX ?= g++
CXXFLAGS ?= -std=c++17 -Wall -Wextra -pedantic -Werror -O2
CPPFLAGS ?= -Iinclude

TARGET := acaderp.exe
BUILD_DIR := build

LIB_SOURCES := \
	src/exceptions/grp_67_ErpException.cpp \
	src/utils/grp_67_Term.cpp \
	src/model/grp_67_Grade.cpp \
	src/model/grp_67_Course.cpp \
	src/model/grp_67_RegularCourse.cpp \
	src/model/grp_67_SuCourse.cpp \
	src/model/grp_67_ThesisCourse.cpp \
	src/model/grp_67_Attempt.cpp \
	src/model/grp_67_Student.cpp \
	src/model/grp_67_ThesisRecord.cpp \
	src/model/grp_67_CourseMaterial.cpp \
	src/core/grp_67_ProgramRules.cpp \
	src/parser/grp_67_CommandParser.cpp \
	src/services/grp_67_Registrar.cpp

APP_SOURCE := src/grp_67_main.cpp

LIB_OBJECTS := $(patsubst src/%.cpp,$(BUILD_DIR)/%.o,$(LIB_SOURCES))
APP_OBJECT := $(BUILD_DIR)/grp_67_main.o

TEST_NAMES := exception_term grade_course student_attempt thesis_material parser registrar
TEST_BINS := $(addprefix $(BUILD_DIR)/grp_67_,$(addsuffix _test.exe,$(TEST_NAMES)))

.PHONY: all clean test unit integration help

all: $(TARGET)

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

$(BUILD_DIR)/%.o: src/%.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -c $< -o $@

$(APP_OBJECT): $(APP_SOURCE) | $(BUILD_DIR)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -c $< -o $@

$(TARGET): $(APP_OBJECT) $(LIB_OBJECTS)
	$(CXX) $(CXXFLAGS) $^ -o $@

$(BUILD_DIR)/grp_67_%_test.exe: tests/grp_67_%_test.cpp $(LIB_OBJECTS) | $(BUILD_DIR)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) $< $(LIB_OBJECTS) -o $@

unit: $(TEST_BINS)
	@set -e; for test in $(TEST_BINS); do \
		echo "Running $$test"; \
		./$$test; \
	done
	@echo "All unit tests passed."

integration: $(TARGET)
	@set -e; found=0; \
	for input in tests/T*.in; do \
		[ -f "$$input" ] || continue; \
		base="$${input%.in}"; \
		expected="$$base.out"; \
		actual="$$base.actual"; \
		if [ ! -f "$$expected" ]; then \
			echo "Missing expected output: $$expected"; exit 1; \
		fi; \
		echo "Running $$input"; \
		./$(TARGET) < "$$input" > "$$actual"; \
		if ! diff -u "$$expected" "$$actual"; then \
			echo "FAILED: $$input"; exit 1; \
		fi; \
		rm -f "$$actual"; \
		found=$$((found + 1)); \
	done; \
	if [ $$found -lt 11 ]; then \
		echo "Expected at least 11 integration tests; found $$found."; exit 1; \
	fi; \
	echo "Passed $$found integration tests."

test: unit integration
	@echo "All unit and integration tests passed."

clean:
	rm -rf $(BUILD_DIR)
	rm -f acaderp acaderp.exe
	rm -f *.exe
	rm -f *.o
	rm -f tests/*.actual

help:
	@echo "make              - build AcadERP"
	@echo "make unit         - build and run C++ unit tests"
	@echo "make integration - run T*.in and compare with T*.out"
	@echo "make test         - run unit and integration tests"
	@echo "make clean        - remove generated files and executables"
