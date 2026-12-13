// OWNER: Member B
// Queue implemented with a linked list. Used for BFS over all (indirect) dependents.
#pragma once

template <typename T>
class LinkedQueue {
public:
    LinkedQueue() {}
    ~LinkedQueue() { /* TODO(B) */ }

    void enqueue(const T& value) { (void)value; /* TODO(B) O(1) via tail pointer */ }
    bool dequeue(T& out) { (void)out; return false; /* TODO(B) O(1) */ }
    bool isEmpty() const { return head == nullptr; }

private:
    struct Node { T data; Node* next; };
    Node* head = nullptr;
    Node* tail = nullptr;
};
