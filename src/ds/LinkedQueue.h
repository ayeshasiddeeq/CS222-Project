// OWNER: Member B
// Queue implemented with a linked list. Used for BFS over all (indirect) dependents.
#pragma once

template <typename T>
class LinkedQueue {
public:
    LinkedQueue() {}
    ~LinkedQueue() {
        T unused;
        while (dequeue(unused)) {
        }
    }

    LinkedQueue(const LinkedQueue&) = delete;
    LinkedQueue& operator=(const LinkedQueue&) = delete;

    void enqueue(const T& value) {
        Node* newNode = new Node;
        newNode->data = value;
        newNode->next = nullptr;
        if (rear == nullptr) {
            rear = newNode;
            front = newNode;
            return;
        }
        rear->next = newNode;
        rear = newNode;
    }
    bool dequeue(T& out) {
        if (front == nullptr) {return false;}
        Node* temp = front;
        out = temp->data;
        front = temp->next;
        if (front == nullptr) {
            rear = nullptr;
        }
        delete temp;
        return true;
    }
    bool isEmpty() const { return front == nullptr; }

private:
    struct Node { T data; Node* next; };
    Node* front = nullptr;
    Node* rear = nullptr;
};
