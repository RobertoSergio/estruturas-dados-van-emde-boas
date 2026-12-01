#include "VanEmdeBoas.hpp"

#include <stdexcept>
#include <utility>

using namespace std;

VanEmdeBoas::VanEmdeBoas(unsigned int bits, bool root)
    : bits(bits),
      lowerBits(bits / 2),
      upperBits(bits - lowerBits),
      isRoot(root) {

    if (bits == 0 || bits > 32) {
        throw invalid_argument("Universo invalido");
    }
}

VanEmdeBoas::Key VanEmdeBoas::high(Key key) const {
    return key >> lowerBits;
}

VanEmdeBoas::Key VanEmdeBoas::low(Key key) const {
    Key mask = (Key{1} << lowerBits) - 1;

    return key & mask;
}

VanEmdeBoas::Key VanEmdeBoas::index(
    Key highPart, Key lowPart) const {

    return (highPart << lowerBits) | lowPart;
}

bool VanEmdeBoas::validKey(Key key) const {
    if (bits == 32) {
        return true;
    }

    return key < (Key{1} << bits);
}

bool VanEmdeBoas::empty() const {
    return !minimum.has_value();
}

VanEmdeBoas::OptionalKey VanEmdeBoas::getMin() const {
    return minimum;
}

VanEmdeBoas::OptionalKey VanEmdeBoas::getMax() const {
    return maximum;
}

void VanEmdeBoas::insertEmpty(Key key) {
    minimum = key;
    maximum = key;
}

bool VanEmdeBoas::contains(Key key) const {
    if (!validKey(key) || empty()) {
        return false;
    }

    if (key == *minimum || key == *maximum) {
        return true;
    }

    if (bits == 1 || !clusters) {
        return false;
    }

    const auto* cluster = clusters->find(high(key));

    if (cluster == nullptr) {
        return false;
    }

    return (*cluster)->contains(low(key));
}

void VanEmdeBoas::insertDistinct(Key key) {
    if (empty()) {
        insertEmpty(key);
        return;
    }

    // O minimo fica fora dos clusters para evitar uma busca recursiva.
    if (key < *minimum) {
        swap(key, *minimum);
    }

    if (bits > 1) {
        if (!clusters) {
            clusters = make_unique<HashTable<NodePtr>>();
        }

        Key highPart = high(key);
        Key lowPart = low(key);

        auto* cluster = clusters->find(highPart);

        if (cluster == nullptr) {
            auto newCluster =
                make_unique<VanEmdeBoas>(lowerBits, false);

            newCluster->insertEmpty(lowPart);

            if (!summary) {
                summary =
                    make_unique<VanEmdeBoas>(upperBits, false);
            }

            summary->insertDistinct(highPart);

            clusters->insert(highPart, move(newCluster));
        } else {
            (*cluster)->insertDistinct(lowPart);
        }
    }

    if (key > *maximum) {
        maximum = key;
    }
}

bool VanEmdeBoas::insert(Key key) {
    if (!validKey(key)) {
        return false;
    }

    if (isRoot) {
        if (!occurrences) {
            occurrences = make_unique<HashTable<uint64_t>>();
        }

        auto* found = occurrences->find(key);
        if (found != nullptr) {
            ++(*found);
            return true;
        }
        occurrences->insert(key, uint64_t{1});
    } else if (contains(key)) {
        return false;
    }

    insertDistinct(key);

    return true;
}

VanEmdeBoas::OptionalKey VanEmdeBoas::successor(Key key) const {
    if (empty() || key >= *maximum) {
        return nullopt;
    }

    if (key < *minimum) {
        return minimum;
    }

    if (bits == 1) {
        return maximum;
    }

    Key highPart = high(key);
    Key lowPart = low(key);

    const auto* cluster = clusters ? clusters->find(highPart) : nullptr;

    if (cluster != nullptr && lowPart < *(*cluster)->getMax()) {
        auto next = (*cluster)->successor(lowPart);

        return index(highPart, *next);
    }

    if (!summary) {
        return nullopt;
    }

    auto nextCluster = summary->successor(highPart);

    if (!nextCluster) {
        return nullopt;
    }

    const auto* next = clusters->find(*nextCluster);

    return index(*nextCluster, *(*next)->getMin());
}

VanEmdeBoas::OptionalKey VanEmdeBoas::predecessor(Key key) const {
    if (empty() || key <= *minimum) {
        return nullopt;
    }

    if (key > *maximum) {
        return maximum;
    }

    if (bits == 1) {
        return minimum;
    }

    Key highPart = high(key);
    Key lowPart = low(key);

    const auto* cluster = clusters ? clusters->find(highPart) : nullptr;

    if (cluster != nullptr && lowPart > *(*cluster)->getMin()) {
        auto previous = (*cluster)->predecessor(lowPart);

        return index(highPart, *previous);
    }

    if (!summary) {
        return minimum;
    }

    auto previousCluster = summary->predecessor(highPart);

    if (!previousCluster) {
        return minimum;
    }

    const auto* previous = clusters->find(*previousCluster);

    return index(*previousCluster, *(*previous)->getMax());
}

void VanEmdeBoas::removeDistinct(Key key) {
    if (minimum == maximum) {
        minimum.reset();
        maximum.reset();
        return;
    }

    if (bits == 1) {
        Key remaining = key == 0 ? 1 : 0;

        minimum = remaining;
        maximum = remaining;

        return;
    }

    if (key == *minimum) {
        Key firstCluster = *summary->getMin();

        auto* cluster = clusters->find(firstCluster);

        key = index(firstCluster, *(*cluster)->getMin());

        minimum = key;
    }

    Key highPart = high(key);
    Key lowPart = low(key);

    auto* cluster = clusters->find(highPart);

    (*cluster)->removeDistinct(lowPart);

    // Libera o cluster quando fica vazio.
    if ((*cluster)->empty()) {
        clusters->remove(highPart);
        summary->removeDistinct(highPart);

        if (summary->empty()) {
            summary.reset();
            clusters.reset();
        }
    }

    if (key == *maximum) {
        if (!summary) {
            maximum = minimum;
        } else {
            Key lastCluster = *summary->getMax();

            auto* last = clusters->find(lastCluster);

            maximum = index(lastCluster, *(*last)->getMax());
        }
    }
}

bool VanEmdeBoas::remove(Key key) {
    if (isRoot) {
        if (!occurrences) {
            return false;
        }

        auto* found = occurrences->find(key);
        if (found == nullptr) {
            return false;
        }
        if (*found > 1) {
            --(*found);
            return true;
        }

        occurrences->remove(key);
        if (occurrences->empty()) {
            occurrences.reset();
        }
    }

    if (!contains(key)) {
        return false;
    }

    removeDistinct(key);

    return true;
}

uint64_t VanEmdeBoas::multiplicity(Key key) const {
    if (!isRoot) {
        return contains(key) ? 1 : 0;
    }

    if (!occurrences) {
        return 0;
    }

    const auto* found = occurrences->find(key);
    return found == nullptr ? 0 : *found;
}
