#include <cassert>
#include <cstdint>
#include <iostream>

#include "../src/core/SimpleTabulationHash.hpp"

using namespace std;

int main() {
    const uint32_t keys[] = {
        0u,
        1u,
        80u,
        255u,
        256u,
        65535u,
        65536u,
        UINT32_MAX
    };

    for (uint32_t key : keys) {
        uint32_t first = SimpleTabulationHash::hash(key);
        uint32_t second = SimpleTabulationHash::hash(key);

        assert(first == second);
    }

    cout << "Testes de Simple Tabulation Hashing passaram.\n";

    return 0;
}