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

struct ReadyTaskLess {
    bool operator()(const Task& a, const Task& b) const {
        if (a.priority != b.priority) {
            return a.priority < b.priority;
        }
        if (a.deadline.isSet() != b.deadline.isSet()) {
            return a.deadline.isSet();
        }
        if (a.deadline.isSet() && !(a.deadline == b.deadline)) {
            return a.deadline < b.deadline;
        }
        return a.id < b.id;
    }
};

void showReadyQueue(const TaskStore& store, const DependencyGraph& graph) {
    LinkedList<int> ready = graph.readyTasks(store);
    if (ready.isEmpty()) {
        std::cout << "No tasks are ready to start right now.\n";
        return;
    }

    MinHeap<Task, ReadyTaskLess> heap;
    for (LinkedList<int>::Node* n = ready.begin(); n != nullptr; n = n->next) {
        heap.push(*store.find(n->data));
    }

    std::cout << "\n--- Ready tasks, most urgent first ---\n";
    int position = 1;
    Task t;
    while (heap.pop(t)) {
        std::cout << position << ". [" << t.id << "] " << t.title
                  << " | P" << t.priority
                  << " | due " << t.deadline.toString()
                  << " | " << t.duration << " day(s)\n";
        position++;
    }
}
