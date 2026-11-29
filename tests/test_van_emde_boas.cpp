#include <cassert>
#include <cstdint>
#include <iostream>

#include "../src/core/VanEmdeBoas.hpp"

using namespace std;

void testEmpty() {
    VanEmdeBoas tree;

    assert(tree.empty());
    assert(!tree.getMin().has_value());
    assert(!tree.getMax().has_value());
    assert(!tree.contains(10));

    cout << "Arvore vazia: OK\n";
}

void testInsertion() {
    VanEmdeBoas tree;

    assert(tree.insert(50));
    assert(tree.insert(20));
    assert(tree.insert(80));
    assert(tree.insert(10));
    assert(tree.insert(100));

    assert(!tree.empty());

    assert(tree.contains(50));
    assert(tree.contains(20));
    assert(tree.contains(80));
    assert(tree.contains(10));
    assert(tree.contains(100));

    assert(!tree.contains(30));
    assert(!tree.contains(90));

    assert(tree.getMin() == 10);
    assert(tree.getMax() == 100);

    cout << "Inclusao e busca: OK\n";
}

void testBaseCase() {
    VanEmdeBoas tree(1);

    assert(tree.insert(1));
    assert(tree.insert(0));

    assert(tree.contains(0));
    assert(tree.contains(1));

    assert(!tree.insert(2));
    assert(!tree.contains(2));

    assert(tree.getMin() == 0);
    assert(tree.getMax() == 1);

    cout << "Caso base: OK\n";
}

void testLimits() {
    VanEmdeBoas tree;

    assert(tree.insert(UINT32_MAX));
    assert(tree.insert(0));
    assert(tree.insert(2147483648u));

    assert(tree.contains(0));
    assert(tree.contains(UINT32_MAX));
    assert(tree.contains(2147483648u));

    assert(tree.getMin() == 0);
    assert(tree.getMax() == UINT32_MAX);

    cout << "Limites de 32 bits: OK\n";
}

void testMultipleClusters() {
    VanEmdeBoas tree;

    for (uint32_t i = 0; i < 1000; ++i) {
        assert(tree.insert(i * 65537u));
    }

    for (uint32_t i = 0; i < 1000; ++i) {
        assert(tree.contains(i * 65537u));
    }

    assert(!tree.contains(12345));

    assert(tree.getMin() == 0);
    assert(tree.getMax() == 999u * 65537u);

    cout << "Multiplos clusters: OK\n";
}

int main() {
    testEmpty();
    testInsertion();
    testBaseCase();
    testLimits();
    testMultipleClusters();

    cout << "Testes iniciais da arvore passaram.\n";

    return 0;
}