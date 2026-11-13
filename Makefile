CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -pedantic -Werror
INCLUDES = -Iinclude
TARGET = acaderp

SOURCES = src/main.cpp \
          src/exceptions/ErpException.cpp \
          src/utils/Term.cpp \
          src/model/Grade.cpp \
          src/model/Course.cpp \
          src/model/RegularCourse.cpp \
          src/model/SuCourse.cpp \
          src/model/ThesisCourse.cpp \
          src/model/Attempt.cpp \
          src/model/Student.cpp \
          src/model/ThesisRecord.cpp \
          src/model/CourseMaterial.cpp \
          src/core/ProgramRules.cpp \
          src/parser/CommandParser.cpp \
          src/services/Registrar.cpp
OBJECTS = $(SOURCES:.cpp=.o)

.PHONY: all test clean
all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CXX) $(CXXFLAGS) $(OBJECTS) -o $(TARGET)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) $(INCLUDES) -c $< -o $@

exception_term_test: tests/exception_term_test.cpp src/exceptions/ErpException.cpp src/utils/Term.cpp
	$(CXX) $(CXXFLAGS) $(INCLUDES) $^ -o $@
grade_course_test: tests/grade_course_test.cpp src/exceptions/ErpException.cpp src/model/Grade.cpp src/model/Course.cpp src/model/RegularCourse.cpp src/model/SuCourse.cpp src/model/ThesisCourse.cpp
	$(CXX) $(CXXFLAGS) $(INCLUDES) $^ -o $@
student_attempt_test: tests/student_attempt_test.cpp src/exceptions/ErpException.cpp src/utils/Term.cpp src/model/Grade.cpp src/model/Course.cpp src/model/RegularCourse.cpp src/model/SuCourse.cpp src/model/ThesisCourse.cpp src/model/Attempt.cpp src/model/Student.cpp
	$(CXX) $(CXXFLAGS) $(INCLUDES) $^ -o $@
thesis_material_test: tests/thesis_material_test.cpp src/exceptions/ErpException.cpp src/utils/Term.cpp src/model/Grade.cpp src/model/ThesisRecord.cpp src/model/CourseMaterial.cpp
	$(CXX) $(CXXFLAGS) $(INCLUDES) $^ -o $@
parser_test: tests/parser_test.cpp src/parser/CommandParser.cpp src/exceptions/ErpException.cpp
	$(CXX) $(CXXFLAGS) $(INCLUDES) $^ -o $@
registrar_test: tests/registrar_test.cpp src/services/Registrar.cpp src/core/ProgramRules.cpp src/exceptions/ErpException.cpp src/utils/Term.cpp src/model/Grade.cpp src/model/Course.cpp src/model/RegularCourse.cpp src/model/SuCourse.cpp src/model/ThesisCourse.cpp src/model/Attempt.cpp src/model/Student.cpp src/model/ThesisRecord.cpp
	$(CXX) $(CXXFLAGS) $(INCLUDES) $^ -o $@

test: exception_term_test grade_course_test student_attempt_test thesis_material_test parser_test registrar_test acaderp
	@set -e; for test in exception_term_test grade_course_test student_attempt_test thesis_material_test parser_test registrar_test; do echo "Running $$test"; ./$$test; done
	@echo "Running command integration tests"
	./acaderp < tests/T09.in > tests/T09.actual
	diff -u tests/T09.out tests/T09.actual
	./acaderp < tests/T10.in > tests/T10.actual
	diff -u tests/T10.out tests/T10.actual
	rm -f tests/T09.actual tests/T10.actual
	@echo "All test cases passed."

clean:
	rm -f $(OBJECTS) $(TARGET) $(TARGET).exe exception_term_test grade_course_test student_attempt_test thesis_material_test parser_test registrar_test tests/T09.actual tests/T10.actual
