// OWNER: Member A
// Stack implemented with a linked list. Used by UndoManager.
#pragma once

template <typename T>
class LinkedStack {
public:
    LinkedStack() {}
    ~LinkedStack() { /* TODO(A): delete all nodes */ }

    void push(const T& value) { (void)value; /* TODO(A) O(1) */ }
    bool pop(T& out) { (void)out; return false; /* TODO(A) O(1) */ }
    bool peek(T& out) const { (void)out; return false; /* TODO(A) */ }
    bool isEmpty() const { return top == nullptr; }
    int size() const { return count; }

private:
    struct Node { T data; Node* next; };
    Node* top = nullptr;
    int count = 0;
};
