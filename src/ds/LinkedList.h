// SHARED FILE - singly linked list used by both members.
// Implemented in the skeleton so both members can start on day 1.
#pragma once

template <typename T>
class LinkedList {
public:
    struct Node {
        T data;
        Node* next;
        Node(const T& d) : data(d), next(nullptr) {}
    };

    LinkedList() : head(nullptr), tail(nullptr), count(0) {}
    LinkedList(const LinkedList& other) : head(nullptr), tail(nullptr), count(0) { copyFrom(other); }
    LinkedList& operator=(const LinkedList& other) {
        if (this != &other) { clear(); copyFrom(other); }
        return *this;
    }
    ~LinkedList() { clear(); }

    void pushBack(const T& value) {             // O(1)
        Node* n = new Node(value);
        if (!head) head = tail = n;
        else { tail->next = n; tail = n; }
        count++;
    }

    void pushFront(const T& value) {            // O(1)
        Node* n = new Node(value);
        n->next = head;
        head = n;
        if (!tail) tail = n;
        count++;
    }

    bool popFront(T& out) {                     // O(1)
        if (!head) return false;
        Node* n = head;
        out = n->data;
        head = head->next;
        if (!head) tail = nullptr;
        delete n;
        count--;
        return true;
    }

    bool contains(const T& value) const {       // O(n)
        for (Node* n = head; n; n = n->next)
            if (n->data == value) return true;
        return false;
    }

    bool remove(const T& value) {               // O(n), removes first match
        Node* prev = nullptr;
        for (Node* n = head; n; prev = n, n = n->next) {
            if (n->data == value) {
                if (prev) prev->next = n->next; else head = n->next;
                if (n == tail) tail = prev;
                delete n;
                count--;
                return true;
            }
        }
        return false;
    }

    void clear() {
        while (head) { Node* n = head; head = head->next; delete n; }
        tail = nullptr;
        count = 0;
    }

    int size() const { return count; }
    bool isEmpty() const { return count == 0; }

    // Iterate like:  for (auto* n = list.begin(); n; n = n->next) { use n->data; }
    Node* begin() const { return head; }

private:
    Node* head;
    Node* tail;
    int count;

    void copyFrom(const LinkedList& other) {
        for (Node* n = other.head; n; n = n->next) pushBack(n->data);
    }
};
