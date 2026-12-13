// OWNER: Member A   (Features 11-12)
// General tree (first-child / next-sibling). Root is a dummy node with id 0;
// projects are its children, subtasks are children of tasks.
#pragma once
#include "../ds/LinkedList.h"

class TaskStore;

class ProjectTree {
public:
    ProjectTree();
    ~ProjectTree();

    bool addNode(int id, int parentId);        // parentId 0 = top-level project
    bool removeNode(int id);                   // what happens to children? decide + document
    bool moveNode(int id, int newParentId);
    LinkedList<int> childrenOf(int id) const;
    LinkedList<int> subtreeOf(int id) const;   // recursive, includes all descendants
    void display(const TaskStore& store) const;            // whole tree, recursive, indented
    void displayFrom(int id, const TaskStore& store) const; // one project
    void rebuild(const TaskStore& store);      // after loading from file, using parentId
    void clear();

private:
    struct Node {
        int id;
        Node* firstChild;
        Node* nextSibling;
    };
    Node* root;
    Node* findNode(Node* start, int id) const; // recursive search
};
