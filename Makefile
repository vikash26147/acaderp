
CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -pedantic -Werror
INCLUDES = -Iinclude

TARGET = acaderp
TEST = thesis_material_tests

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
          src/model/CourseMaterial.cpp

OBJECTS = $(SOURCES:.cpp=.o)

TEST_SOURCES = src/exceptions/ErpException.cpp \
               src/utils/Term.cpp \
               src/model/Grade.cpp \
               src/model/ThesisRecord.cpp \
               src/model/CourseMaterial.cpp

.PHONY: all test clean

all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CXX) $(CXXFLAGS) $(OBJECTS) -o $(TARGET)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) $(INCLUDES) -c $< -o $@

$(TEST): tests/thesis_material_test.cpp $(TEST_SOURCES)
	$(CXX) $(CXXFLAGS) $(INCLUDES) $^ -o $(TEST)

test: $(TEST)
	./$(TEST)

clean:
	rm -f $(OBJECTS) $(TARGET) $(TARGET).exe $(TEST)
