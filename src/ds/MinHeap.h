// OWNER: Member B
// Binary min-heap on an array = priority queue of ready-to-start tasks.
// "Smaller" is decided by the comparator: e.g. priority first, then earlier deadline.
#pragma once

template <typename T, typename LessThan>
class MinHeap {
public:
    MinHeap(int initialCapacity = 16) {
        if (initialCapacity < 0) {
            initialCapacity = 1;
        }
        capacity = initialCapacity;
        data = new T[capacity];
        count = 0;
    }
    ~MinHeap() { delete[] data; }

    MinHeap(const MinHeap&) = delete;
    MinHeap& operator=(const MinHeap&) = delete;

    void push(const T& value) {
        if (count == capacity){
            grow();
        }
        data[count] = value;
        siftUp(count);
        count++;
    }

    bool pop(T& out) {
        if (count == 0) {
            return false;
        }
        out = data[0];
        count--;
        if (count > 0) {
            data[0] = data[count];  //root filled by last value
            siftDown(0);        //last value sifted down to its appropriate position
        }
        return true;
    }
    bool peek(T& out) const {
        if (count == 0) {
            return false;
        }
        out = data[0];
        return true;
    }
    bool isEmpty() const { return count == 0; }
    int size() const { return count; }

private:
    T* data = nullptr;
    int capacity = 0;
    int count = 0;
    LessThan less;

    void siftUp(int i) {    //moves a child node up if parent is greater
        while (i>0) {
            int parent = (i-1)/2;
            if (less(data[i],data[parent])) {
                T temp = data[i];
                data[i] = data[parent];
                data[parent] = temp;
                i = parent;
            }
            else {
                break;
            }
        }
    }
    void siftDown(int i) {      //moves a parent node down if child is smaller
        while (true) {
            int left = 2 * i + 1;
            int right = 2 * i + 2;
            int smallest = i;
            if (left < count && less(data[left], data[smallest])) {
                smallest = left;
            }
            if (right < count && less(data[right], data[smallest])) {
                smallest = right;
            }
            if (smallest == i) {
                break;               }
            T temp = data[i];
            data[i] = data[smallest];
            data[smallest] = temp;
            i = smallest;
        }
    }
    void grow() {
        int newCapacity = capacity * 2;
        T* bigger = new T[newCapacity];
        for (int i = 0; i < count; i++) {
            bigger[i] = data[i];
        }
        delete[] data;
        data = bigger;
        capacity = newCapacity;
    }
};
