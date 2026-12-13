// OWNER: Member B
#include "Scheduler.h"
#include "../core/TaskStore.h"
#include "DependencyGraph.h"
#include "../ds/MinHeap.h"
#include <iostream>

namespace Scheduler {

void showReadyQueue(const TaskStore& store, const DependencyGraph& graph) {
    (void)store; (void)graph;
    std::cout << "(ready queue not implemented yet)\n"; // TODO(B)
}

void showSorted(const TaskStore& store, SortKey key) {
    (void)store; (void)key;
    std::cout << "(sorting not implemented yet)\n";     // TODO(B)
}

int criticalPath(const TaskStore& store, const DependencyGraph& graph, LinkedList<int>& path) {
    (void)store; (void)graph; (void)path;
    return -1;                                         // TODO(B)
}

}
