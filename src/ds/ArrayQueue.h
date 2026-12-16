// OWNER: Member B
// Circular queue on an array. Used for Kahn's topological sort (BFS).
#pragma once

template <typename T>
class ArrayQueue {
public:
    ArrayQueue(int initialCapacity = 16) {
        if (initialCapacity<1) {
            initialCapacity = 1;
        }
        capacity = initialCapacity;
        data = new T[capacity];
        front = 0;
        count = 0;
    }
    ~ArrayQueue() {
        delete[] data;
    }

    ArrayQueue(const ArrayQueue&) = delete;
    ArrayQueue& operator = (const ArrayQueue&) = delete;

    void enqueue(const T& value) {
        if (count == capacity) {
            grow();
        }
        int rear = (front + count) % capacity;
        data[rear] = value;
        count ++;
    }
    bool dequeue(T& out) {
        if (count == 0) {
            return false;
        }
        out = data[front];
        front = (front + 1) % capacity;
        count --;
        return true;
    }
    bool isEmpty() const { return count == 0; }
    int size() const { return count; }

private:
    T* data = nullptr;
    int capacity = 0;
    int front = 0;
    int count = 0;

    void grow() {
        int newCapacity = capacity * 2;
        T* bigger = new T[capacity];
        for (int i = 0 ; i < count ; i++) {
            bigger[i] = data[(front + i) % capacity];
        }
        delete[] data;
        data = bigger;
        capacity = newCapacity;
        front = 0;
    }
};
