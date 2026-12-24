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

void HashTable::insert(Node* node) {
    if (node == nullptr)
        return;
    
    Node* existing = find(node->number);

    if (existing != nullptr) {
        if (existing != node)
            delete node;
        return;
    }

    if (size + 1 > capacity * MAXIMUM_LOAD_FACTOR) {
        rehash(capacity * 2);
    }

    int index = hash(node->number);

    buckets[index].pushBack(node);
    size++;
}

Node* HashTable::find(int number) const {
    int index = hash(number);
    auto current = buckets[index].head();

    while (current != nullptr) {
        if (current->value->number == number)
            return current->value;
        current = current->next;
    }

    return nullptr;
}

int HashTable::hash(int number) const {
    int index = number % capacity;
    if(index<0)
    {
        index+=capacity;
    }
    return index;
}

void HashTable::rehash(int newCapacity) {
    DynamicList<Node*>* newBuckets = new DynamicList<Node*>[newCapacity];

    int oldCapacity = capacity;
    DynamicList<Node*>* oldBuckets = buckets;

    capacity = newCapacity;

    for (int i = 0; i < oldCapacity; i++) {
        auto current = oldBuckets[i].head();
        
        while (current != nullptr) {
            Node* node = current->value;
            
            int index = hash(node->number);

            newBuckets[index].pushBack(node);

            current = current->next;
        }
    }
    delete[] oldBuckets;
    buckets = newBuckets;
}