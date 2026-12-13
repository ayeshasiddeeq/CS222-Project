// OWNER: Member B
// Circular queue on an array. Used for Kahn's topological sort (BFS).
#pragma once

template <typename T>
class ArrayQueue {
public:
    explicit ArrayQueue(int initialCapacity = 16) { (void)initialCapacity; /* TODO(B) */ }
    ~ArrayQueue() { /* TODO(B) */ }

    void enqueue(const T& value) { (void)value; /* TODO(B) wrap around with % capacity, grow when full */ }
    bool dequeue(T& out) { (void)out; return false; /* TODO(B) */ }
    bool isEmpty() const { return count == 0; }
    int size() const { return count; }

private:
    T* data = nullptr;
    int capacity = 0;
    int front = 0;
    int count = 0;
};
