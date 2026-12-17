#pragma once

template <typename T>
class LinkedStack {
public:
    LinkedStack() {}
    ~LinkedStack() {
        while (top != nullptr) {
            Node* oldTop = top;
            top = top->next;
            delete oldTop;
        }
    }

    // We never copy a stack, so copying is turned off.
    LinkedStack(const LinkedStack&) = delete;
    LinkedStack& operator=(const LinkedStack&) = delete;

    // Puts a value on top. O(1)
    void push(const T& value) {
        Node* node = new Node{value, top};   // new node points to the old top
        top = node;
        count++;
    }

    // Takes the top value off. Returns false if the stack is empty. O(1)
    bool pop(T& out) {
        if (top == nullptr) {
            return false;
        }
        Node* oldTop = top;
        out = oldTop->data;
        top = top->next;
        delete oldTop;
        count--;
        return true;
    }

    // Looks at the top value without removing it. O(1)
    bool peek(T& out) const {
        if (top == nullptr) {
            return false;
        }
        out = top->data;
        return true;
    }
    bool isEmpty() const { return top == nullptr; }
    int size() const { return count; }

private:
    struct Node { T data; Node* next; };
    Node* top = nullptr;
    int count = 0;
};