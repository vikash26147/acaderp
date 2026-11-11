CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -pedantic -Werror
INCLUDES = -Iinclude

TARGET = acaderp
TEST = exception_term_tests

SOURCES = src/main.cpp \
          src/exceptions/ErpException.cpp \
          src/utils/Term.cpp

OBJECTS = $(SOURCES:.cpp=.o)

TEST_SOURCES = src/exceptions/ErpException.cpp \
               src/utils/Term.cpp

.PHONY: all test clean

all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CXX) $(CXXFLAGS) $(OBJECTS) -o $(TARGET)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) $(INCLUDES) -c $< -o $@

$(TEST): tests/exception_term_test.cpp $(TEST_SOURCES)
	$(CXX) $(CXXFLAGS) $(INCLUDES) $^ -o $(TEST)

test: $(TEST)
	./$(TEST)

clean:
	rm -f $(OBJECTS) $(TARGET) $(TARGET).exe $(TEST)
