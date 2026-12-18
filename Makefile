CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -Wpedantic -Iinclude -Iinclude/core -Iinclude/abilities -Iinclude/statuses -Iinclude/items -Iinclude/levels -Iinclude/ui -Iinclude/save -finput-charset=UTF-8 -fexec-charset=UTF-8

SRCS = $(shell find src -type f -name '*.cpp' | sort)
HEADERS = $(shell find include -type f -name '*.hpp' | sort)
TARGET = build/game

all: $(TARGET)

$(TARGET): $(SRCS) $(HEADERS)
	mkdir -p build
	$(CXX) $(CXXFLAGS) $(SRCS) -o $(TARGET)

clean:
	rm -f $(TARGET) *.o

run: all
	./$(TARGET)

.PHONY: all clean run
