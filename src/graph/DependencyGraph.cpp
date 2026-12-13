// OWNER: Member B
#include "DependencyGraph.h"
#include "../core/TaskStore.h"
#include <iostream>

DependencyGraph::DependencyGraph() {}
DependencyGraph::~DependencyGraph() { clear(); }

void DependencyGraph::addTask(int id) { (void)id; /* TODO(B) */ }
LinkedList<Edge> DependencyGraph::removeTask(int id) { (void)id; return LinkedList<Edge>(); /* TODO(B) */ }
bool DependencyGraph::addDependency(int p, int d) { (void)p; (void)d; return false; /* TODO(B) */ }
bool DependencyGraph::removeDependency(int p, int d) { (void)p; (void)d; return false; /* TODO(B) */ }
bool DependencyGraph::wouldCreateCycle(int p, int d) const { (void)p; (void)d; return false; /* TODO(B) */ }
LinkedList<int> DependencyGraph::prerequisitesOf(int id) const { (void)id; return LinkedList<int>(); }
LinkedList<int> DependencyGraph::dependentsOf(int id) const { (void)id; return LinkedList<int>(); }
LinkedList<int> DependencyGraph::allDependents(int id) const { (void)id; return LinkedList<int>(); }
bool DependencyGraph::hasCycle() const { return false; /* TODO(B) */ }
bool DependencyGraph::topologicalOrder(LinkedList<int>& order) const { (void)order; return false; }
LinkedList<int> DependencyGraph::readyTasks(const TaskStore& store) const { (void)store; return LinkedList<int>(); }

void DependencyGraph::display(const TaskStore& store) const {
    (void)store;
    std::cout << "(dependency graph not implemented yet)\n"; // TODO(B)
}

LinkedList<Edge> DependencyGraph::getAllEdges() const { return LinkedList<Edge>(); /* TODO(B) */ }
void DependencyGraph::clear() { /* TODO(B) */ }
