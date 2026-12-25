#ifndef HASH_TABLE_HPP
#define HASH_TABLE_HPP

#include "Node.hpp"
#include "DynamicList.hpp"

// Node lookup by cafe number.
// Owns inserted Node objects; callers use non-owning Node*.
class HashTable {
static const int INITIAL_CAPACITY = 16;
static constexpr double MAXIMUM_LOAD_FACTOR = 0.75;
public:
    HashTable();
    ~HashTable();

    HashTable(const HashTable&) = delete;
    HashTable& operator=(const HashTable&) = delete;

    void insert(Node* node); 
    Node* find(int number) const;

private:
    DynamicList<Node*>* buckets;

    int capacity;
    int size;

    int hash(int number) const;
    void rehash(int newCapacity);
    // TODO: storage and collision handling.
    // Raw arrays are allowed here; STL containers are not.
};

#endif
