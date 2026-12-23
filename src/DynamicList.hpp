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

    //additional operations
    void pushFront(const T& value);
    void popFront();
    template <typename Pred>
    bool removeFirstIf(Pred pred);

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
    clear();
}

template <typename T>
void DynamicList<T>::pushBack(const T& value) {
    Item* new_tail = new Item {value, nullptr};
    
    if (tail_ == nullptr) {
        head_ == new_tail;
    }
    else {
        tail_->next = new_tail;
    }

    tail_ = new_tail;
    size_++;
}

template <typename T>
int DynamicList<T>::size() const {
    return size_;
}

template <typename T>
bool DynamicList<T>::isEmpty() const {
    return size_ == 0;
}

template <typename T>
typename DynamicList<T>::Item* DynamicList<T>::head() const {
    return head_;
}

template <typename T>
void DynamicList<T>::clear() {
    while (head_ != nullptr) {
        Item* temp = head_;
        head_ = head_->next;
        delete temp;
    }

    tail_ = nullptr;
    size_ = 0;
}

template <typename T>
void DynamicList<T>::pushFront(const T& value) {
    Item* new_head = new Item {value, head_};
    head_ = new_head;

    if (tail_ == nullptr) {
        tail_ = new_head;
    }

    size_++;
}

template <typename T>
void DynamicList<T>::popFront() {
    if (head_ == nullptr) return;

    Item* prev_head = head_;
    head_ = head_->next;

    delete prev_head;
    size_--;

    if (head_ == nullptr) {
        tail_ == nullptr;
    }
}

template <typename T>
template <typename Pred>
bool DynamicList<T>::removeFirstIf(Pred pred) {
    Item* prev = nullptr;
    Item* current = head_;
    
    while (current != nullptr) {
        if (pred(current->value)) {
            if (prev == nullptr) {
                head_ = current->next;
            }
            else {
                prev->next = current->next;
            }

            if (current == tail_) {
                tail_ = prev;
            }

            delete current;
            size_--;
            return true;
        }
        prev = current;
        current = current->next;
    }
    return false;
}

#endif