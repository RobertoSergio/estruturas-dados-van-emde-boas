CXX = g++
CXXFLAGS = -std=c++20 -Wall -Wextra -pedantic

TARGET = programa
SRC = $(wildcard src/*.cpp src/core/*.cpp)
HEADERS = $(wildcard src/core/*.hpp)

TEST_HASH = test_hash
TEST_HASH_SRC = tests/test_simple_tabulation_hash.cpp \
                src/core/SimpleTabulationHash.cpp

TEST_TABLE = test_hash_table
TEST_TABLE_SRC = tests/test_hash_table.cpp \
                 src/core/SimpleTabulationHash.cpp

TEST_VEB = test_veb
TEST_VEB_SRC = tests/test_van_emde_boas.cpp \
               src/core/VanEmdeBoas.cpp \
               src/core/SimpleTabulationHash.cpp

.PHONY: build run test clean

build: $(TARGET)

$(TARGET): $(SRC) $(HEADERS)
	$(CXX) $(CXXFLAGS) $(SRC) -o $(TARGET)

run: build
	./$(TARGET)

$(TEST_HASH): $(TEST_HASH_SRC) $(HEADERS)
	$(CXX) $(CXXFLAGS) $(TEST_HASH_SRC) -o $(TEST_HASH)

$(TEST_TABLE): $(TEST_TABLE_SRC) $(HEADERS)
	$(CXX) $(CXXFLAGS) $(TEST_TABLE_SRC) -o $(TEST_TABLE)

$(TEST_VEB): $(TEST_VEB_SRC) $(HEADERS)
	$(CXX) $(CXXFLAGS) $(TEST_VEB_SRC) -o $(TEST_VEB)

test: $(TEST_HASH) $(TEST_TABLE) $(TEST_VEB)
	./$(TEST_HASH)
	./$(TEST_TABLE)
	./$(TEST_VEB)

clean:
	rm -f $(TARGET) $(TEST_HASH) $(TEST_TABLE) $(TEST_VEB)