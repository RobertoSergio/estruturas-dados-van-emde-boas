#include "VanEmdeBoas.hpp"

#include <stdexcept>
#include <utility>

using namespace std;

VanEmdeBoas::VanEmdeBoas(unsigned int bits)
    : bits(bits),
      lowerBits(bits / 2),
      upperBits(bits - lowerBits) {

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

    if (bits == 1) {
        return false;
    }

    const auto* cluster = clusters.find(high(key));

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

    if (key < *minimum) {
        swap(key, *minimum);
    }

    if (bits > 1) {
        Key highPart = high(key);
        Key lowPart = low(key);

        auto* cluster = clusters.find(highPart);

        if (cluster == nullptr) {
            auto newCluster =
                make_unique<VanEmdeBoas>(lowerBits);

            newCluster->insertEmpty(lowPart);

            if (!summary) {
                summary =
                    make_unique<VanEmdeBoas>(upperBits);
            }

            summary->insertDistinct(highPart);

            clusters.insert(highPart, move(newCluster));
        } else {
            (*cluster)->insertDistinct(lowPart);
        }
    }

    if (key > *maximum) {
        maximum = key;
    }
}

bool VanEmdeBoas::insert(Key key) {
    if (!validKey(key) || contains(key)) {
        return false;
    }

    insertDistinct(key);

    return true;
}