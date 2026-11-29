CXX = g++
CXXFLAGS = -std=c++20 -Wall -Wextra -pedantic

TARGET = programa
SRC = $(wildcard src/*.cpp src/core/*.cpp)
HEADERS = $(wildcard src/core/*.hpp)

TEST_HASH = test_hash
TEST_HASH_SRC = tests/test_simple_tabulation_hash.cpp \
                src/core/SimpleTabulationHash.cpp

.PHONY: build run test clean

build: $(TARGET)

$(TARGET): $(SRC) $(HEADERS)
	$(CXX) $(CXXFLAGS) $(SRC) -o $(TARGET)

run: build
	./$(TARGET)

$(TEST_HASH): $(TEST_HASH_SRC) $(HEADERS)
	$(CXX) $(CXXFLAGS) $(TEST_HASH_SRC) -o $(TEST_HASH)

test: $(TEST_HASH)
	./$(TEST_HASH)

clean:
	rm -f $(TARGET) $(TEST_HASH)