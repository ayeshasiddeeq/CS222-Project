// OWNER: Member B
#include "App.h"
#include "Input.h"
#include <iostream>

static void showReadyTasks(const TaskStore& store, const DependencyGraph& graph);
static void showAllDependents(const TaskStore& store, const DependencyGraph& graph);
static void showCycleCheck(const DependencyGraph& graph);
static void showExecutionOrder(const TaskStore& store, const DependencyGraph& graph);

void App::dependencyMenu() {
    while (true) {
        std::cout << "\n--- Dependencies ---\n"
                  << "1. Add dependency\n"
                  << "2. Remove dependency\n"
                  << "3. Show all dependencies\n"
                  << "4. Tasks ready to start\n"
                  << "5. All tasks affected by a task (direct + indirect)\n"
                  << "6. Check for circular dependencies\n"
                  << "7. Valid execution order (topological sort)\n"
                  << "0. Back\n";
        switch (Input::readInt("Choice: ", 0, 7)) {
            case 1: addDependencyFlow(); break;
            case 2: removeDependencyFlow(); break;
            case 3: graph.display(store); break;
            case 4: showReadyTasks(store, graph); break;
            case 5: showAllDependents(store, graph); break;
            case 6: showCycleCheck(graph); break;
            case 7: showExecutionOrder(store, graph); break;
            case 0: return;
        }
    }
}

static void printTaskName(const TaskStore& store, int id) {
    const Task* t = store.find(id);
    if (t != nullptr) {
        std::cout << "[" << id << "] " << t->title;
    } else {
        std::cout << "[" << id << "]";
    }
}

void App::addDependencyFlow() {
    if (!requireManager()) return;
    std::cout << "\n--- Add dependency ---\n"
              << "Example: if task 3 must finish before task 5 can start,\n"
              << "the prerequisite is 3 and the dependent is 5.\n";
    int pre = Input::readInt("Prerequisite task id (0 to cancel): ", 0, 1000000);
    if (pre == 0) {
        return;
    }
    int dep = Input::readInt("Dependent task id (0 to cancel): ", 0, 1000000);
    if (dep == 0) {
        return;
    }

    if (!store.exists(pre) || !store.exists(dep)) {
        std::cout << "Both tasks must exist.\n";
        return;
    }
    if (pre == dep) {
        std::cout << "A task cannot depend on itself.\n";
        return;
    }
    if (graph.wouldCreateCycle(pre, dep)) {
        std::cout << "Not added: this would create a circular dependency.\n";
        return;
    }
    if (!graph.addDependency(pre, dep)) {
        std::cout << "Not added: this dependency already exists.\n";
        return;
    }

    Operation op;
    op.type = OpType::ADD_DEPENDENCY;
    op.edge.from = pre;
    op.edge.to = dep;
    undo.record(op);

    std::cout << "Added: ";
    printTaskName(store, pre);
    std::cout << " must finish before ";
    printTaskName(store, dep);
    std::cout << ".\n";
}

void App::removeDependencyFlow() {
    if (!requireManager()) return;
    std::cout << "\n--- Remove dependency ---\n";
    int pre = Input::readInt("Prerequisite task id (0 to cancel): ", 0, 1000000);
    if (pre == 0) {
        return;
    }
    int dep = Input::readInt("Dependent task id (0 to cancel): ", 0, 1000000);
    if (dep == 0) {
        return;
    }

    if (!graph.removeDependency(pre, dep)) {
        std::cout << "There is no dependency " << pre << " -> " << dep << ".\n";
        return;
    }

    Operation op;
    op.type = OpType::REMOVE_DEPENDENCY;
    op.edge.from = pre;
    op.edge.to = dep;
    undo.record(op);

    std::cout << "Dependency removed.\n";
}

static void printIdList(const TaskStore& store, const LinkedList<int>& ids) {
    for (LinkedList<int>::Node* n = ids.begin(); n != nullptr; n = n->next) {
        std::cout << "  ";
        printTaskName(store, n->data);
        std::cout << "\n";
    }
}

static void showReadyTasks(const TaskStore& store, const DependencyGraph& graph) {
    LinkedList<int> ready = graph.readyTasks(store);
    if (ready.isEmpty()) {
        std::cout << "No tasks are ready to start right now.\n";
        return;
    }
    std::cout << "\nReady to start (all prerequisites completed):\n";
    printIdList(store, ready);
}

static void showAllDependents(const TaskStore& store, const DependencyGraph& graph) {
    int id = Input::readInt("Task id (0 to cancel): ", 0, 1000000);
    if (id == 0) {
        return;
    }
    if (!store.exists(id)) {
        std::cout << "No task with id " << id << ".\n";
        return;
    }
    LinkedList<int> all = graph.allDependents(id);
    if (all.isEmpty()) {
        std::cout << "No other task depends on this one.\n";
        return;
    }
    std::cout << all.size() << " task(s) depend on ";
    printTaskName(store, id);
    std::cout << " (directly or indirectly):\n";
    printIdList(store, all);
}

static void showCycleCheck(const DependencyGraph& graph) {
    if (graph.hasCycle()) {
        std::cout << "Circular dependency found! Some tasks wait for each other,\n"
                  << "so they can never start. Remove one of those dependencies.\n";
    } else {
        std::cout << "No circular dependencies.\n"
                  << "(New dependencies that would create one are always refused.)\n";
    }
}

static void showExecutionOrder(const TaskStore& store, const DependencyGraph& graph) {
    LinkedList<int> order;
    if (!graph.topologicalOrder(order)) {
        std::cout << "There is no valid order because of a circular dependency.\n";
        return;
    }
    if (order.isEmpty()) {
        std::cout << "No tasks yet.\n";
        return;
    }
    std::cout << "\nA valid order to do the tasks in:\n";
    int position = 1;
    for (LinkedList<int>::Node* n = order.begin(); n != nullptr; n = n->next) {
        std::cout << "  " << position << ". ";
        printTaskName(store, n->data);
        std::cout << "\n";
        position++;
    }
}


