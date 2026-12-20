# Makefile for GIKI Campus Navigator
CXX      = g++
CXXFLAGS = -std=c++11 -Wall -Wextra -g
SOURCES  = src/main.cpp src/CampusNavigator.cpp src/StudentMenu.cpp src/AdminMenu.cpp
HEADERS  = $(wildcard src/*.h)
TARGET   = campus

all: $(TARGET)

$(TARGET): $(SOURCES) $(HEADERS)
	$(CXX) $(CXXFLAGS) $(SOURCES) -o $(TARGET)

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET) $(TARGET).exe
