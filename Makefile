CXX = g++
CXXFLAGS = -std=c++20 -Wall -Wextra -pedantic

INPUT ?= entrada.in

TARGET = programa
SRC = $(wildcard src/*.cpp src/core/*.cpp)
HEADERS = $(wildcard src/core/*.hpp)

TEST_HASH = test_hash
TEST_HASH_SRC = tests/test_hash_function.cpp \
                src/core/HashFunction.cpp

TEST_TABLE = test_hash_table
TEST_TABLE_SRC = tests/test_hash_table.cpp \
                 src/core/HashFunction.cpp

TEST_VEB = test_veb
TEST_VEB_SRC = tests/test_van_emde_boas.cpp \
               src/core/VanEmdeBoas.cpp \
               src/core/HashFunction.cpp

.PHONY: build run test clean

build: $(TARGET)

$(TARGET): $(SRC) $(HEADERS)
	$(CXX) $(CXXFLAGS) $(SRC) -o $(TARGET)

run: build
	./$(TARGET) < $(INPUT)

$(TEST_HASH): $(TEST_HASH_SRC) $(HEADERS)
	$(CXX) $(CXXFLAGS) $(TEST_HASH_SRC) -o $(TEST_HASH)

$(TEST_TABLE): $(TEST_TABLE_SRC) $(HEADERS)
	$(CXX) $(CXXFLAGS) $(TEST_TABLE_SRC) -o $(TEST_TABLE)

$(TEST_VEB): $(TEST_VEB_SRC) $(HEADERS)
	$(CXX) $(CXXFLAGS) $(TEST_VEB_SRC) -o $(TEST_VEB)

unit-test: $(TEST_HASH) $(TEST_TABLE) $(TEST_VEB)
	./$(TEST_HASH)
	./$(TEST_TABLE)
	./$(TEST_VEB)

test: build
	@set -e; found=0; \
	for input in tests/oficiais/*.in; do \
		[ -f "$$input" ] || continue; \
		found=1; \
		output="$${input%.in}.out"; \
		actual="$${input%.in}.actual"; \
		./$(TARGET) < "$$input" > "$$actual"; \
		if [ -f "$$output" ]; then \
			if diff -u "$$output" "$$actual"; then \
				echo "PASS: $$input"; \
			else \
				rm -f "$$actual"; \
				exit 1; \
			fi; \
		else \
			cat "$$actual"; \
			echo "Executado sem arquivo esperado: $$input"; \
		fi; \
		rm -f "$$actual"; \
	done; \
	[ "$$found" -eq 1 ] || { echo "Nenhum arquivo .in encontrado em tests/oficiais/"; exit 1; }

clean:
	rm -f $(TARGET) $(TEST_HASH) $(TEST_TABLE) $(TEST_VEB)
