#include "HashTable.hpp"

HashTable::HashTable() {
    size = 0;
    capacity = INITIAL_CAPACITY;
    buckets = new DynamicList<Node*>[capacity];
}

HashTable::~HashTable() {
    // TODO: delete owned nodes and table memory.
    for(int i = 0; i < capacity; i++) {
        auto current = buckets[i].head();

        while (current != nullptr) {
            delete current -> value;
            current = current->next;
        }

        buckets[i].clear();
    }

    delete[] buckets;
}

void HashTable::insert(Node* /*node*/) {
    // TODO
}

Node* HashTable::find(int /*number*/) const {
    // TODO
    return nullptr;
}

int HashTable::hash(int /*number*/) const {
    // TODO
    return 0;
}