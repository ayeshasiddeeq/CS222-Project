#include "ProjectTree.h"
#include "TaskStore.h"
#include <iostream>

ProjectTree::ProjectTree() : root(new Node{0, nullptr, nullptr}) {}
ProjectTree::~ProjectTree() { clear(); delete root; }

// Feature 11: add a task under its parent (parentId 0 = top-level project). O(n)
bool ProjectTree::addNode(int id, int parentId) {
    if (findNode(root, id) != nullptr) {
        return false;   // already in the tree
    }
    Node* parent = findNode(root, parentId);
    if (parent == nullptr) {
        return false;   // parent does not exist
    }
    Node* node = new Node{id, nullptr, nullptr};
    appendChild(parent, node);
    return true;
}

// Adds child at the END of parent's child list, so subtasks keep the order they were added.
void ProjectTree::appendChild(Node* parent, Node* child) {
    child->nextSibling = nullptr;
    if (parent->firstChild == nullptr) {
        parent->firstChild = child;
        return;
    }
    Node* last = parent->firstChild;
    while (last->nextSibling != nullptr) {
        last = last->nextSibling;
    }
    last->nextSibling = child;
}
// Recursive: finds the node whose child list contains id.
ProjectTree::Node* ProjectTree::findParent(Node* start, int id) const {
    if (start == nullptr) {
        return nullptr;
    }
    for (Node* child = start->firstChild; child != nullptr; child = child->nextSibling) {
        if (child->id == id) {
            return start;
        }
    }
    Node* found = findParent(start->firstChild, id);
    if (found != nullptr) {
        return found;
    }
    return findParent(start->nextSibling, id);
}

// Takes child out of parent's child list (does not delete it).
void ProjectTree::unlink(Node* parent, Node* child) {
    if (parent->firstChild == child) {
        parent->firstChild = child->nextSibling;
    } else {
        Node* before = parent->firstChild;
        while (before != nullptr && before->nextSibling != child) {
            before = before->nextSibling;
        }
        if (before != nullptr) {
            before->nextSibling = child->nextSibling;
        }
    }
    child->nextSibling = nullptr;
}

// Removes one task. Its subtasks (if any) move up to its parent.
bool ProjectTree::removeNode(int id) {
    if (id == 0) {
        return false;   // never remove the root
    }
    Node* node = findNode(root, id);
    if (node == nullptr) {
        return false;
    }
    Node* parent = findParent(root, id);
    unlink(parent, node);

    Node* child = node->firstChild;
    while (child != nullptr) {
        Node* nextChild = child->nextSibling;
        appendChild(parent, child);
        child = nextChild;
    }
    delete node;
    return true;
}

// Moves a task (with all its subtasks) under a new parent.
bool ProjectTree::moveNode(int id, int newParentId) {
    if (id == 0) {
        return false;
    }
    Node* node = findNode(root, id);
    Node* newParent = findNode(root, newParentId);
    if (node == nullptr || newParent == nullptr) {
        return false;
    }
    // cannot move a task under itself or under one of its own subtasks
    if (newParent == node || findNode(node->firstChild, newParentId) != nullptr) {
        return false;
    }
    Node* oldParent = findParent(root, id);
    unlink(oldParent, node);
    appendChild(newParent, node);
    return true;
}
// Direct subtasks only.
LinkedList<int> ProjectTree::childrenOf(int id) const {
    LinkedList<int> result;
    Node* node = findNode(root, id);
    if (node == nullptr) {
        return result;
    }
    for (Node* child = node->firstChild; child != nullptr; child = child->nextSibling) {
        result.pushBack(child->id);
    }
    return result;
}

// Every subtask under id, at every level (not including id itself).
LinkedList<int> ProjectTree::subtreeOf(int id) const {
    LinkedList<int> result;
    Node* node = findNode(root, id);
    if (node != nullptr) {
        collect(node, result);
    }
    return result;
}

// Recursive: adds every descendant of node to out.
void ProjectTree::collect(Node* node, LinkedList<int>& out) const {
    for (Node* child = node->firstChild; child != nullptr; child = child->nextSibling) {
        out.pushBack(child->id);
        collect(child, out);
    }
}

// Feature 12: prints every project and its subtasks.
void ProjectTree::display(const TaskStore& store) const {
    if (root->firstChild == nullptr) {
        std::cout << "No projects yet.\n";
        return;
    }
    std::cout << "\n--- Projects and subtasks ---\n";
    for (Node* project = root->firstChild; project != nullptr; project = project->nextSibling) {
        printNode(project, store, 0);
    }
}

// Feature 12: prints one task and everything under it.
void ProjectTree::displayFrom(int id, const TaskStore& store) const {
    Node* node = findNode(root, id);
    if (node == nullptr || id == 0) {
        std::cout << "Task " << id << " is not in the tree.\n";
        return;
    }
    printNode(node, store, 0);
}

// Recursive: prints node, then each child one level deeper.
void ProjectTree::printNode(Node* node, const TaskStore& store, int depth) const {
    for (int i = 0; i < depth; i++) {
        std::cout << "    ";
    }
    const Task* t = store.find(node->id);
    std::cout << (depth == 0 ? "* " : "- ") << "[" << node->id << "] "
              << (t ? t->title : "?") << "  (" << (t ? statusToString(t->status) : "?") << ")\n";

    for (Node* child = node->firstChild; child != nullptr; child = child->nextSibling) {
        printNode(child, store, depth + 1);
    }
}
// Builds the tree again from every task's parentId (after loading the file).
void ProjectTree::rebuild(const TaskStore& store) {
    clear();
    LinkedList<int> ids = store.allIds();

    // pass 1: put every task directly under the root
    for (LinkedList<int>::Node* n = ids.begin(); n != nullptr; n = n->next) {
        addNode(n->data, 0);
    }
    // pass 2: move each task under its real parent
    for (LinkedList<int>::Node* n = ids.begin(); n != nullptr; n = n->next) {
        const Task* t = store.find(n->data);
        if (t != nullptr && t->parentId != 0) {
            moveNode(t->id, t->parentId);
        }
    }
}

// Deletes every node except the root.
void ProjectTree::clear() {
    deleteAll(root->firstChild);
    root->firstChild = nullptr;
}

// Recursive: deletes node, all its children and all its next siblings.
void ProjectTree::deleteAll(Node* node) {
    if (node == nullptr) {
        return;
    }
    deleteAll(node->firstChild);
    deleteAll(node->nextSibling);
    delete node;
}
// Recursive search for the node with this id, starting at 'start'.
// It looks at start, then inside start's children, then at start's next siblings.
ProjectTree::Node* ProjectTree::findNode(Node* start, int id) const {
    if (start == nullptr) {
        return nullptr;
    }
    if (start->id == id) {
        return start;
    }
    Node* found = findNode(start->firstChild, id);
    if (found != nullptr) {
        return found;
    }
    return findNode(start->nextSibling, id);
}
