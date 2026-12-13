// OWNER: Member B
#include "App.h"
#include "Input.h"
#include "../graph/Scheduler.h"
#include "../graph/Reports.h"
#include <iostream>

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
            case 5: { LinkedList<int> path;
                      int total = Scheduler::criticalPath(store, graph, path);
                      std::cout << "Critical path length: " << total << " day(s)\n"; // TODO(B): print path
                      break; }
            case 6: Reports::deadlineWarnings(store); break;
            case 7: Reports::statusLists(store, graph); break;
            case 8: Reports::progressReport(store, graph); break;
            case 0: return;
        }
    }
}
