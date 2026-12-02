CXX     ?= g++
CXXFLAGS = -std=c++20 -O2 -Wall -Wextra -Werror -Iinclude
BUILD    = build

SRC     = $(wildcard src/*.cpp)
HEADERS = $(wildcard include/*.hpp)
TESTS   = $(wildcard tests/*.cpp)
BENCH   = $(wildcard bench/*.cpp)

.PHONY: all test bench clean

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