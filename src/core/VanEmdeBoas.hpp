#ifndef VAN_EMDE_BOAS_HPP
#define VAN_EMDE_BOAS_HPP

#include <cstdint>
#include <memory>
#include <optional>

#include "HashTable.hpp"

class VanEmdeBoas {
private:
    using Key = uint32_t;
    using NodePtr = std::unique_ptr<VanEmdeBoas>;
    using OptionalKey = std::optional<Key>;

    unsigned int bits;
    unsigned int lowerBits;
    unsigned int upperBits;

    OptionalKey minimum;
    OptionalKey maximum;

    NodePtr summary;
    HashTable<NodePtr> clusters;

    Key high(Key key) const;
    Key low(Key key) const;
    Key index(Key highPart, Key lowPart) const;

    bool validKey(Key key) const;

    void insertEmpty(Key key);
    void insertDistinct(Key key);
    void removeDistinct(Key key);

public:
    explicit VanEmdeBoas(unsigned int bits = 32);

    bool empty() const;
    bool contains(Key key) const;
    bool insert(Key key);
    bool remove(Key key);

    OptionalKey getMin() const;
    OptionalKey getMax() const;
    OptionalKey successor(Key key) const;
    OptionalKey predecessor(Key key) const;
};

#endif