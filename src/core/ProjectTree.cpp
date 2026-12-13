// OWNER: Member A
#include "ProjectTree.h"
#include "TaskStore.h"
#include <iostream>

ProjectTree::ProjectTree() : root(new Node{0, nullptr, nullptr}) {}
ProjectTree::~ProjectTree() { clear(); delete root; }

bool ProjectTree::addNode(int id, int parentId) { (void)id; (void)parentId; return false; /* TODO(A) */ }
bool ProjectTree::removeNode(int id) { (void)id; return false; /* TODO(A) */ }
bool ProjectTree::moveNode(int id, int newParentId) { (void)id; (void)newParentId; return false; /* TODO(A) */ }
LinkedList<int> ProjectTree::childrenOf(int id) const { (void)id; return LinkedList<int>(); /* TODO(A) */ }
LinkedList<int> ProjectTree::subtreeOf(int id) const { (void)id; return LinkedList<int>(); /* TODO(A) */ }

void ProjectTree::display(const TaskStore& store) const {
    (void)store;
    std::cout << "(project tree not implemented yet)\n"; // TODO(A): recursive print with indentation
}
void ProjectTree::displayFrom(int id, const TaskStore& store) const { (void)id; (void)store; /* TODO(A) */ }
void ProjectTree::rebuild(const TaskStore& store) { (void)store; /* TODO(A) */ }
void ProjectTree::clear() { /* TODO(A): delete all nodes under root (recursive) */ }
ProjectTree::Node* ProjectTree::findNode(Node* start, int id) const { (void)start; (void)id; return nullptr; /* TODO(A) */ }
