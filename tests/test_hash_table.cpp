#include <cassert>
#include <cstdint>
#include <iostream>

#include "../src/core/HashTable.hpp"

using namespace std;

void testBasicOperations() {
    HashTable<int> table;

    assert(table.empty());
    assert(table.size() == 0);

    assert(table.insert(10, 100));
    assert(table.insert(20, 200));
    assert(table.insert(30, 300));

    assert(table.size() == 3);

    assert(*table.find(10) == 100);
    assert(*table.find(20) == 200);
    assert(*table.find(30) == 300);

    assert(table.find(40) == nullptr);

    assert(!table.insert(10, 999));
    assert(*table.find(10) == 100);

    assert(table.remove(20));
    assert(!table.contains(20));
    assert(!table.remove(20));

    assert(table.size() == 2);

    cout << "Operacoes basicas: OK\n";
}

void testCollisions() {
    HashTable<int> table;

    uint32_t keys[4];
    size_t found = 0;

    for (uint32_t key = 0; key < 1000000 && found < 4; ++key) {
        if (SimpleTabulationHash::hash(key) % 8 == 7) {
            keys[found++] = key;
        }
    }

    assert(found == 4);

    for (int i = 0; i < 4; ++i) {
        assert(table.insert(keys[i], i));
    }

    assert(table.remove(keys[0]));

    for (int i = 1; i < 4; ++i) {
        assert(table.contains(keys[i]));
        assert(*table.find(keys[i]) == i);
    }

    assert(table.remove(keys[2]));
    assert(table.contains(keys[3]));

    cout << "Colisoes e remocoes: OK\n";
}

void testResize() {
    HashTable<int> table;

    assert(table.capacity() == 8);

    for (uint32_t i = 0; i < 100; ++i) {
        assert(table.insert(i, i * 10));
    }

    assert(table.size() == 100);
    assert(table.capacity() == 256);

    for (uint32_t i = 0; i < 100; ++i) {
        assert(*table.find(i) == static_cast<int>(i * 10));
    }

    for (uint32_t i = 0; i < 95; ++i) {
        assert(table.remove(i));
    }

    assert(table.size() == 5);
    assert(table.capacity() == 32);

    for (uint32_t i = 95; i < 100; ++i) {
        assert(table.contains(i));
        assert(table.remove(i));
    }

    assert(table.empty());
    assert(table.capacity() == 8);

    cout << "Expansao e reducao: OK\n";
}

void testLimits() {
    HashTable<int> table;

    assert(table.insert(0, 10));
    assert(table.insert(UINT32_MAX, 20));

    assert(*table.find(0) == 10);
    assert(*table.find(UINT32_MAX) == 20);

    assert(table.remove(0));
    assert(table.remove(UINT32_MAX));
    assert(table.empty());

    cout << "Limites de 32 bits: OK\n";
}

int main() {
    testBasicOperations();
    testCollisions();
    testResize();
    testLimits();

    cout << "Testes da tabela hash passaram.\n";

    return 0;
}