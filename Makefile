CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -pedantic -Isrc
SOURCES = $(wildcard src/*.cpp)
TARGET = bookstore

all: $(TARGET)

$(TARGET): $(SOURCES)
	$(CXX) $(CXXFLAGS) $(SOURCES) -o $(TARGET)

clean:
	rm -f $(TARGET) $(TARGET).exe

.PHONY: all clean
