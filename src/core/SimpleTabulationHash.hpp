#ifndef SIMPLE_TABULATION_HASH_HPP
#define SIMPLE_TABULATION_HASH_HPP

#include <array>
#include <cstdint>

class SimpleTabulationHash {
private:
    using Tables = std::array<
        std::array<uint32_t, 256>, 4>;

    static const Tables tables;

    static Tables initializeTables();

public:
    static uint32_t hash(uint32_t key);
};

#endif