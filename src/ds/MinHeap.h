// OWNER: Member B
// Binary min-heap on an array = priority queue of ready-to-start tasks.
// "Smaller" is decided by the comparator: e.g. priority first, then earlier deadline.
#pragma once

template <typename T, typename LessThan>
class MinHeap {
public:
    explicit MinHeap(int initialCapacity = 16) { (void)initialCapacity; /* TODO(B) */ }
    ~MinHeap() { /* TODO(B) */ }

    void push(const T& value) { (void)value; /* TODO(B) append + siftUp, O(log n) */ }
    bool pop(T& out) { (void)out; return false; /* TODO(B) swap root with last + siftDown, O(log n) */ }
    bool peek(T& out) const { (void)out; return false; /* TODO(B) */ }
    bool isEmpty() const { return count == 0; }
    int size() const { return count; }

private:
    T* data = nullptr;
    int capacity = 0;
    int count = 0;
    LessThan less;

    void siftUp(int i) { (void)i; /* TODO(B) */ }
    void siftDown(int i) { (void)i; /* TODO(B) */ }
};
