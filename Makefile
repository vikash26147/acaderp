CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -pedantic -Werror
INCLUDES = -Iinclude

TARGET = acaderp

SOURCES = src/main.cpp
OBJECTS = $(SOURCES:.cpp=.o)

.PHONY: all clean

all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CXX) $(CXXFLAGS) $(OBJECTS) -o $(TARGET)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) $(INCLUDES) -c $< -o $@

clean:
	rm -f $(OBJECTS) $(TARGET) $(TARGET).exe
