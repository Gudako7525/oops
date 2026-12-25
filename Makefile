CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -Wpedantic -Werror -Iinclude
ASAN_FLAGS = -fsanitize=address,undefined -g

SRCS = src/Exceptions.cpp \
       src/ValidationUtils.cpp \
       src/FileCommands.cpp \
       src/ModifyCommands.cpp \
       src/StructureCommands.cpp

TEST_BIN = build/test_bryan_part1

.PHONY: all test clean

all: test

test: $(SRCS) tests/test_bryan_part1.cpp
	mkdir -p build
	$(CXX) $(CXXFLAGS) $(ASAN_FLAGS) $(SRCS) tests/test_bryan_part1.cpp -o $(TEST_BIN)
	./$(TEST_BIN)

clean:
	rm -rf build
