CXX     ?= g++
CXXFLAGS = -std=c++20 -O2 -Wall -Wextra -Werror -Iinclude
BUILD    = build

SRC     = $(wildcard src/*.cpp)
HEADERS = $(wildcard include/*.hpp)
TESTS   = $(wildcard tests/*.cpp)
BENCH   = $(wildcard bench/*.cpp)

.PHONY: all test bench asan clean

all: $(BUILD)/tests $(BUILD)/bench

$(BUILD):
	mkdir -p $(BUILD)

$(BUILD)/tests: $(SRC) $(TESTS) $(HEADERS) | $(BUILD)
	$(CXX) $(CXXFLAGS) $(SRC) $(TESTS) -o $@

$(BUILD)/bench: $(SRC) $(BENCH) $(HEADERS) | $(BUILD)
	$(CXX) $(CXXFLAGS) $(SRC) $(BENCH) -o $@

test: $(BUILD)/tests
	./$(BUILD)/tests

bench: $(BUILD)/bench
	./$(BUILD)/bench

clean:
	rm -rf $(BUILD)
ASAN_FLAGS = -fsanitize=address -fno-omit-frame-pointer -g

$(BUILD)/tests_asan: $(SRC) $(TESTS) $(HEADERS) | $(BUILD)
	$(CXX) $(CXXFLAGS) $(ASAN_FLAGS) $(SRC) $(TESTS) -o $@

asan: $(BUILD)/tests_asan
	./$(BUILD)/tests_asan
