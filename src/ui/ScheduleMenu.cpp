// OWNER: Member B
#include "App.h"
#include "Input.h"
#include "../graph/Scheduler.h"
#include "../graph/Reports.h"
#include <iostream>

static void showCriticalPath(const TaskStore& store, const DependencyGraph& graph);


void App::scheduleMenu() {
    while (true) {
        std::cout << "\n--- Scheduling and reports ---\n"
                  << "1. Priority queue of ready tasks\n"
                  << "2. Sort tasks by priority\n"
                  << "3. Sort tasks by deadline\n"
                  << "4. Sort tasks by duration\n"
                  << "5. Critical path\n"
                  << "6. Deadline warnings\n"
                  << "7. Completed / pending / available tasks\n"
                  << "8. Full progress report\n"
                  << "0. Back\n";
        switch (Input::readInt("Choice: ", 0, 8)) {
            case 1: Scheduler::showReadyQueue(store, graph); break;
            case 2: Scheduler::showSorted(store, SortKey::PRIORITY); break;
            case 3: Scheduler::showSorted(store, SortKey::DEADLINE); break;
            case 4: Scheduler::showSorted(store, SortKey::DURATION); break;
            case 5: showCriticalPath(store, graph); break;

            case 6: Reports::deadlineWarnings(store); break;
            case 7: Reports::statusLists(store, graph); break;
            case 8: Reports::progressReport(store, graph); break;
            case 0: return;
        }
    }
}

static void showCriticalPath(const TaskStore& store, const DependencyGraph& graph) {
    LinkedList<int> path;
    int total = Scheduler::criticalPath(store, graph, path);
    if (total < 0) {
        std::cout << "No critical path: the dependencies have a cycle.\n";
        return;
    }
    if (path.isEmpty()) {
        std::cout << "No tasks yet.\n";
        return;
    }
    std::cout << "\n--- Critical path (longest chain of dependent tasks) ---\n";
    bool first = true;
    for (LinkedList<int>::Node* n = path.begin(); n != nullptr; n = n->next) {
        const Task* t = store.find(n->data);
        if (!first) {
            std::cout << "  ->\n";
        }
        std::cout << "  [" << n->data << "] " << (t ? t->title : "?")
                  << " (" << (t ? t->duration : 0) << " day(s))";
        first = false;
    }
    std::cout << "\nTotal: " << total << " day(s). A delay in any of these tasks delays the whole project.\n";
}
