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

static bool comesBefore(const Task& a, const Task& b, SortKey key) {
    if (key == SortKey::PRIORITY) {
        if (a.priority != b.priority) {
            return a.priority < b.priority;
        }
    } else if (key == SortKey::DEADLINE) {
        // tasks with no deadline go to the end
        if (a.deadline.isSet() != b.deadline.isSet()) {
            return a.deadline.isSet();
        }
        if (a.deadline.isSet() && !(a.deadline == b.deadline)) {
            return a.deadline < b.deadline;
        }
    } else {
        if (a.duration != b.duration) {
            return a.duration < b.duration;
        }
    }
    return a.id < b.id;   // tie: smaller id first
}

static void insertionSort(Task arr[], int n, SortKey key) {
    for (int i = 1; i < n; i++) {
        Task current = arr[i];
        int j = i - 1;
        while (j >= 0 && comesBefore(current, arr[j], key)) {
            arr[j + 1] = arr[j];   // shift bigger items one place right
            j--;
        }
        arr[j + 1] = current;
    }
}
void showSorted(const TaskStore& store, SortKey key) {
    int count = store.count();
    if (count == 0) {
        std::cout << "No tasks yet.\n";
        return;
    }

    Task* arr = new Task[count];
    LinkedList<int> ids = store.allIds();
    int i = 0;
    for (LinkedList<int>::Node* n = ids.begin(); n != nullptr; n = n->next) {
        arr[i] = *store.find(n->data);
        i++;
    }

    insertionSort(arr, count, key);
    const char* algorithm = "insertion sort";

    const char* keyName = "priority";
    if (key == SortKey::DEADLINE) keyName = "deadline";
    if (key == SortKey::DURATION) keyName = "duration";

    std::cout << "\n--- Tasks sorted by " << keyName << " (" << algorithm << ") ---\n";
    for (int k = 0; k < count; k++) {
        std::cout << "[" << arr[k].id << "] " << arr[k].title
                  << " | P" << arr[k].priority
                  << " | due " << arr[k].deadline.toString()
                  << " | " << arr[k].duration << " day(s)"
                  << " | " << statusToString(arr[k].status) << "\n";
    }
    delete[] arr;
}
