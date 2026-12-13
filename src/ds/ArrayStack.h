// OWNER: Member B
// Stack implemented with a dynamic array (brief asks for stacks with BOTH arrays and linked lists).
// Suggested use: iterative DFS / reversing the critical path.
#pragma once

template <typename T>
class ArrayStack {
public:
    explicit ArrayStack(int initialCapacity = 16) { (void)initialCapacity; /* TODO(B) */ }
    ~ArrayStack() { /* TODO(B) delete[] data */ }

    void push(const T& value) { (void)value; /* TODO(B) grow by doubling when full */ }
    bool pop(T& out) { (void)out; return false; /* TODO(B) */ }
    bool isEmpty() const { return topIndex == 0; }
    int size() const { return topIndex; }

private:
    T* data = nullptr;
    int capacity = 0;
    int topIndex = 0;
};
