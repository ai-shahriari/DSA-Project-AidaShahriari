#ifndef DYNAMIC_LIST_HPP
#define DYNAMIC_LIST_HPP

// Project-owned singly linked list. STL containers are not allowed.
template <typename T>
class DynamicList {
public:
    struct Item {
        T value;
        Item* next;
    };

    DynamicList() = default;
    ~DynamicList();

    DynamicList(const DynamicList&) = delete;
    DynamicList& operator=(const DynamicList&) = delete;

    void pushBack(const T& value);
    int size() const;
    bool isEmpty() const;
    Item* head() const; 
    void clear();

    // TODO: add any extra operations you need, for example:
    //   void pushFront(const T& value);
    //   void popFront();
    //   template <typename Pred> bool removeFirstIf(Pred pred);
    // Removal must keep head_, tail_ and size_ correct.

private:
    Item* head_ = nullptr;
    Item* tail_ = nullptr;
    int size_ = 0;
};

template <typename T>
DynamicList<T>::~DynamicList() {
    // TODO
}

template <typename T>
void DynamicList<T>::pushBack(const T& /*value*/) {
    // TODO
}

template <typename T>
int DynamicList<T>::size() const {
    // TODO
    return 0;
}

template <typename T>
bool DynamicList<T>::isEmpty() const {
    // TODO
    return true;
}

template <typename T>
typename DynamicList<T>::Item* DynamicList<T>::head() const {
    // TODO
    return nullptr;
}

template <typename T>
void DynamicList<T>::clear() {
    // TODO
}

#endif
