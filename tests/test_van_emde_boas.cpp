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

void testSuccessor() {
    VanEmdeBoas tree(8);

    assert(!tree.successor(0));

    tree.insert(10);

    assert(tree.successor(0) == 10);
    assert(!tree.successor(10));

    tree.insert(20);
    tree.insert(25);
    tree.insert(50);
    tree.insert(80);
    tree.insert(100);

    assert(tree.successor(10) == 20);
    assert(tree.successor(20) == 25);
    assert(tree.successor(21) == 25);
    assert(tree.successor(25) == 50);
    assert(tree.successor(50) == 80);
    assert(tree.successor(90) == 100);
    assert(!tree.successor(100));
    assert(!tree.successor(256));

    VanEmdeBoas base(1);

    base.insert(0);
    base.insert(1);

    assert(base.successor(0) == 1);
    assert(!base.successor(1));

    VanEmdeBoas limits;

    limits.insert(0);
    limits.insert(UINT32_MAX);

    assert(limits.successor(0) == UINT32_MAX);
    assert(limits.successor(UINT32_MAX - 1) == UINT32_MAX);
    assert(!limits.successor(UINT32_MAX));

    cout << "Sucessor: OK\n";
}

void testPredecessor() {
    VanEmdeBoas tree(8);

    assert(!tree.predecessor(0));
    assert(!tree.predecessor(100));

    tree.insert(10);

    assert(!tree.predecessor(10));
    assert(tree.predecessor(11) == 10);

    tree.insert(20);
    tree.insert(25);
    tree.insert(50);
    tree.insert(80);
    tree.insert(100);

    assert(!tree.predecessor(0));
    assert(!tree.predecessor(10));
    assert(tree.predecessor(20) == 10);
    assert(tree.predecessor(25) == 20);
    assert(tree.predecessor(24) == 20);
    assert(tree.predecessor(50) == 25);
    assert(tree.predecessor(70) == 50);
    assert(tree.predecessor(100) == 80);
    assert(tree.predecessor(101) == 100);
    assert(tree.predecessor(256) == 100);

    VanEmdeBoas base(1);

    base.insert(0);
    base.insert(1);

    assert(!base.predecessor(0));
    assert(base.predecessor(1) == 0);
    assert(base.predecessor(2) == 1);

    VanEmdeBoas limits;

    limits.insert(0);
    limits.insert(UINT32_MAX - 1);
    limits.insert(UINT32_MAX);

    assert(!limits.predecessor(0));
    assert(limits.predecessor(1) == 0);
    assert(limits.predecessor(UINT32_MAX - 1) == 0);
    assert(limits.predecessor(UINT32_MAX) == UINT32_MAX - 1);

    cout << "Predecessor: OK\n";
}

void testRemoval() {
    VanEmdeBoas tree(8);

    assert(!tree.remove(10));

    tree.insert(10);
    tree.insert(20);
    tree.insert(25);
    tree.insert(50);
    tree.insert(80);
    tree.insert(100);

    assert(!tree.remove(99));

    assert(tree.remove(25));
    assert(!tree.contains(25));
    assert(tree.successor(20) == 50);
    assert(tree.predecessor(50) == 20);

    assert(tree.remove(10));
    assert(tree.getMin() == 20);

    assert(tree.remove(100));
    assert(tree.getMax() == 80);

    assert(tree.remove(20));
    assert(tree.remove(50));
    assert(tree.remove(80));

    assert(tree.empty());
    assert(!tree.getMin());
    assert(!tree.getMax());

    assert(tree.insert(42));
    assert(tree.contains(42));
    assert(tree.remove(42));
    assert(tree.empty());

    VanEmdeBoas base(1);

    base.insert(0);
    base.insert(1);

    assert(base.remove(0));
    assert(base.getMin() == 1);
    assert(base.getMax() == 1);

    assert(base.remove(1));
    assert(base.empty());

    VanEmdeBoas limits;

    limits.insert(0);
    limits.insert(UINT32_MAX - 1);
    limits.insert(UINT32_MAX);

    assert(limits.remove(UINT32_MAX));
    assert(limits.getMax() == UINT32_MAX - 1);

    assert(limits.remove(0));
    assert(limits.getMin() == UINT32_MAX - 1);

    assert(limits.remove(UINT32_MAX - 1));
    assert(limits.empty());

    cout << "Remocao: OK\n";
}

int main() {
    testEmpty();
    testInsertion();
    testBaseCase();
    testLimits();
    testMultipleClusters();
    testSuccessor();
    testPredecessor();
    testRemoval();
    
    cout << "Testes iniciais da arvore passaram.\n";

    return 0;
}