// OWNER: Member B
#include "Scheduler.h"
#include "../core/TaskStore.h"
#include "DependencyGraph.h"
#include "../ds/MinHeap.h"
#include "../ds/ArrayStack.h"
#include <iostream>

namespace Scheduler {
    int criticalPath(const TaskStore& store, const DependencyGraph& graph, LinkedList<int>& path) {
    path.clear();
    LinkedList<int> order;
    if (!graph.topologicalOrder(order)) {
        return -1;
    }
    if (order.isEmpty()) {
        return 0;
    }


    int size = store.peekNextId();
    int* finish = new int[size];
    int* previous = new int[size];
    for (int i = 0; i < size; i++) {
        finish[i] = 0;
        previous[i] = 0;
    }

    int lastTask = 0;
    for (LinkedList<int>::Node* n = order.begin(); n != nullptr; n = n->next) {
        int id = n->data;
        if (id >= size) {
            continue;
        }
        const Task* t = store.find(id);
        int duration = (t != nullptr) ? t->duration : 0;

        int longestBefore = 0;
        LinkedList<int> pre = graph.prerequisitesOf(id);
        for (LinkedList<int>::Node* p = pre.begin(); p != nullptr; p = p->next) {
            if (p->data < size && finish[p->data] > longestBefore) {
                longestBefore = finish[p->data];
                previous[id] = p->data;
            }
        }
        finish[id] = longestBefore + duration;

        if (lastTask == 0 || finish[id] > finish[lastTask]) {
            lastTask = id;
        }
    }

    int total = finish[lastTask];

    ArrayStack<int> stack;
    int current = lastTask;
    while (current != 0) {
        stack.push(current);
        current = previous[current];
    }
    int id;
    while (stack.pop(id)) {
        path.pushBack(id);
    }

    delete[] finish;
    delete[] previous;
    return total;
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
                arr[j + 1] = arr[j];
                j--;
            }
            arr[j + 1] = current;
        }
    }

    static void merge(Task arr[], Task temp[], int left, int mid, int right, SortKey key) {
        int i = left;
        int j = mid + 1;
        int k = left;
        while (i <= mid && j <= right) {
            if (comesBefore(arr[j], arr[i], key)) {
                temp[k] = arr[j];
                j++;
            } else {
                temp[k] = arr[i];
                i++;
            }
            k++;
        }
        while (i <= mid) {
            temp[k] = arr[i];
            i++;
            k++;
        }
        while (j <= right) {
            temp[k] = arr[j];
            j++;
            k++;
        }
        for (int x = left; x <= right; x++) {
            arr[x] = temp[x];
        }
    }

    static void mergeSort(Task arr[], Task temp[], int left, int right, SortKey key) {
        if (left >= right) {
            return;
        }
        int mid = (left + right) / 2;
        mergeSort(arr, temp, left, mid, key);
        mergeSort(arr, temp, mid + 1, right, key);
        merge(arr, temp, left, mid, right, key);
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

        const char* algorithm;
        if (count <= 10) {
            insertionSort(arr, count, key);
            algorithm = "insertion sort";
        } else {
            Task* temp = new Task[count];
            mergeSort(arr, temp, 0, count - 1, key);
            delete[] temp;
            algorithm = "merge sort";
        }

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
}

