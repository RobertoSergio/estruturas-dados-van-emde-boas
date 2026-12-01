#include "core/VanEmdeBoas.hpp"

#include <cstdint>
#include <iostream>
#include <limits>
#include <string>

int main() {
    VanEmdeBoas tree;

    std::string operation;
    while (std::cin >> operation) {
        if (operation == "IMP") {
            std::cout << "IMP\n";

            bool first = true;
            auto key = tree.getMin();
            while (key) {
                const auto count = tree.multiplicity(*key);
                for (std::uint64_t i = 0; i < count; ++i) {
                    if (!first) {
                        std::cout << ", ";
                    }
                    std::cout << *key;
                    first = false;
                }
                key = tree.successor(*key);
            }
            std::cout << '\n';
            continue;
        }

        std::uint64_t parsedKey = 0;
        if (!(std::cin >> parsedKey) ||
            parsedKey > std::numeric_limits<std::uint32_t>::max()) {
            return 1;
        }
        const auto key = static_cast<std::uint32_t>(parsedKey);

        if (operation == "INC") {
            tree.insert(key);
        } else if (operation == "REM") {
            tree.remove(key);
        } else if (operation == "SUC") {
            std::cout << "SUC " << key << '\n';
            const auto result = tree.successor(key);
            if (result) {
                std::cout << *result << '\n';
            } else {
                std::cout << "inf\n";
            }
        } else if (operation == "PRE") {
            std::cout << "PRE " << key << '\n';
            const auto result = tree.predecessor(key);
            if (result) {
                std::cout << *result << '\n';
            } else {
                std::cout << "-inf\n";
            }
        } else {
            return 1;
        }
    }

    return 0;
}
