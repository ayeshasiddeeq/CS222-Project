// OWNER: Member A
#include "Reports.h"
#include "../core/TaskStore.h"
#include "DependencyGraph.h"
#include "Scheduler.h"
#include <iostream>

namespace Reports {

void deadlineWarnings(const TaskStore& store, int withinDays) {
    (void)store; (void)withinDays;
    std::cout << "(deadline warnings not implemented yet)\n"; // TODO(A)
}

void statusLists(const TaskStore& store, const DependencyGraph& graph) {
    (void)store; (void)graph;
    std::cout << "(status lists not implemented yet)\n";      // TODO(A)
}

double completionPercent(const TaskStore& store) { (void)store; return 0.0; /* TODO(A) */ }

void progressReport(const TaskStore& store, const DependencyGraph& graph) {
    (void)store; (void)graph;
    std::cout << "(progress report not implemented yet)\n";   // TODO(A)
}

}
