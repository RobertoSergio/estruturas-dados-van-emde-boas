#ifndef HASH_TABLE_HPP
#define HASH_TABLE_HPP

#include <cstddef>
#include <cstdint>
#include <optional>
#include <utility>
#include <vector>

#include "HashFunction.hpp"

template <typename T>
class HashTable {
private:
    using Size = std::size_t;

    struct Entry {
        uint32_t key;
        T value;
    };

    using Slot = std::optional<Entry>;
    using Storage = std::vector<Slot>;

    static constexpr Size MIN_CAPACITY = 8;

    Storage entries;
    Size count = 0;

    Size hashIndex(uint32_t key) const {
        return HashFunction::hash(key) % entries.size();
    }

    Size nextPosition(Size index) const {
        return (index + 1) % entries.size();
    }

    Size findPosition(uint32_t key) const {
        Size index = hashIndex(key);
        Size probes = 0;

        while (probes < entries.size() && entries[index].has_value()) {
            if (entries[index]->key == key) {
                return index;
            }

            index = nextPosition(index);
            ++probes;
        }

        return index;
    }

    void resize(Size newCapacity) {
        using std::move;

        auto oldEntries = move(entries);

        entries = Storage(newCapacity);
        
        // Recalcula as posicoes das entradas com a nova capacidade.
        for (auto& entry : oldEntries) {
            if (entry.has_value()) {
                Size index = findPosition(entry->key);
                entries[index] = move(entry);
            }
        }
    }

    Size distance(Size start, Size end) const {
        return (end + entries.size() - start) % entries.size();
    }

    void repairCluster(Size emptyPosition) {
        using std::move;

        Size current = nextPosition(emptyPosition);

        // Move a entrada se a vaga estiver no seu caminho de sondagem.
        while (entries[current].has_value()) {
            Size original = hashIndex(entries[current]->key);

            if (distance(original, emptyPosition) <
                distance(original, current)) {

                entries[emptyPosition] = move(entries[current]);
                entries[current].reset();

                emptyPosition = current;
            }

            current = nextPosition(current);
        }
    }

public:
    HashTable() : entries(MIN_CAPACITY) {}

    Size size() const {
        return count;
    }

    Size capacity() const {
        return entries.size();
    }

    bool empty() const {
        return count == 0;
    }

    T* find(uint32_t key) {
        Size index = findPosition(key);

        if (!entries[index].has_value()) {
            return nullptr;
        }

        return &entries[index]->value;
    }

    const T* find(uint32_t key) const {
        Size index = findPosition(key);

        if (!entries[index].has_value()) {
            return nullptr;
        }

        return &entries[index]->value;
    }

    bool contains(uint32_t key) const {
        return find(key) != nullptr;
    }

    bool insert(uint32_t key, T value) {
        using std::move;

        Size index = findPosition(key);

        if (entries[index].has_value()) {
            return false;
        }

        if (count + 1 > entries.size() / 2 || count == entries.size()) {
            resize(entries.size() * 2);
            index = findPosition(key);
        }

        entries[index] = Entry{key, move(value)};
        ++count;

        return true;
    }

    bool remove(uint32_t key) {
        Size index = findPosition(key);

        if (!entries[index].has_value()) {
            return false;
        }

        entries[index].reset();
        --count;

        repairCluster(index);

        if (entries.size() > MIN_CAPACITY &&
            count <= entries.size() / 8) {
            resize(entries.size() / 2);
        }

        return true;
    }
};

#endif
