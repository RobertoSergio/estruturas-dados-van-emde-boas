#include "SimpleTabulationHash.hpp"
#include <random>

using namespace std;

const SimpleTabulationHash::Tables
    SimpleTabulationHash::tables =
        SimpleTabulationHash::initializeTables();

SimpleTabulationHash::Tables
SimpleTabulationHash::initializeTables() {
    Tables result{};

    random_device rd;
    mt19937 generator(rd());

    for (auto& table : result) {
        for (auto& value : table) {
            value = generator();
        }
    }

    return result;
}

uint32_t SimpleTabulationHash::hash(uint32_t key) {
    uint32_t result = 0;

    for (int i = 0; i < 4; ++i) {
        uint32_t byte = (key >> (8 * i)) & 0xFF;
        result ^= tables[i][byte];
    }

    return result;
}