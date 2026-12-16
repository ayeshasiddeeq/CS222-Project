// OWNER: Member B
// Stack implemented with a dynamic array (brief asks for stacks with BOTH arrays and linked lists).
// Suggested use: iterative DFS / reversing the critical path.
#pragma once

template <typename T>
class ArrayStack {
public:
    ArrayStack(int initialCapacity = 16) {
        if (initialCapacity < 1) {
            initialCapacity = 1;
        }
        capacity = initialCapacity;
        data = new T[capacity];
        topIndex = 0;
    }

    ~ArrayStack() {
        delete[] data;
    }

    void push(const T& value) {
        if (topIndex == capacity) {
            grow();
        }
        data[topIndex] = value;
        topIndex++;
    }
    bool pop(T& out) {
        if (topIndex == 0) {
            return false;
        }
        topIndex--;
        out = data[topIndex];
        return true;
    }
    bool isEmpty() const { return topIndex == 0; }
    int size() const { return topIndex; }



private:
    T* data = nullptr;
    int capacity = 0;
    int topIndex = 0;

    void grow() {
        int newCapacity = capacity * 2;
        T* bigger = new T[newCapacity];
        for (int i = 0; i < topIndex; i++) {
            bigger[i] = data[i];
        }
        delete[] data;
        data = bigger;
        capacity = newCapacity;
    }
};
