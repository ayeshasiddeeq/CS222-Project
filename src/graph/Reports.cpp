// OWNER: Member A
#include "Reports.h"
#include "../core/TaskStore.h"
#include "DependencyGraph.h"
#include "Scheduler.h"
#include <iostream>
#include <iomanip>

namespace Reports {

// Feature 16: overdue tasks, and tasks due within 'withinDays' days. O(n)
void deadlineWarnings(const TaskStore& store, int withinDays) {
    Date today = Date::today();
    std::cout << "\n--- Deadline warnings (today is " << today.toString() << ") ---\n";

    int overdue = 0;
    int soon = 0;
    LinkedList<int> ids = store.allIds();
    for (LinkedList<int>::Node* n = ids.begin(); n != nullptr; n = n->next) {
        const Task* t = store.find(n->data);
        if (t == nullptr || t->isCompleted() || !t->deadline.isSet()) {
            continue;
        }
        int daysLeft = today.daysUntil(t->deadline);
        if (daysLeft < 0) {
            std::cout << "OVERDUE   [" << t->id << "] " << t->title
                      << " - was due " << t->deadline.toString()
                      << " (" << -daysLeft << " day(s) late)\n";
            overdue++;
        } else if (daysLeft <= withinDays) {
            std::cout << "DUE SOON  [" << t->id << "] " << t->title
                      << " - due " << t->deadline.toString();
            if (daysLeft == 0) {
                std::cout << " (today)\n";
            } else {
                std::cout << " (in " << daysLeft << " day(s))\n";
            }
            soon++;
        }
    }

    if (overdue == 0 && soon == 0) {
        std::cout << "No overdue tasks, and nothing is due in the next " << withinDays << " day(s).\n";
    } else {
        std::cout << overdue << " overdue, " << soon << " due soon.\n";
    }
}

// Helper: one line for a task in a report.
static void printReportLine(const Task* t) {
    std::cout << "  [" << t->id << "] " << t->title
              << " (" << statusToString(t->status) << ", due " << t->deadline.toString() << ")\n";
}

// Feature 18: completed / pending / available-now lists.
void statusLists(const TaskStore& store, const DependencyGraph& graph) {
    LinkedList<int> ids = store.allIds();

    std::cout << "\nCompleted:\n";
    int count = 0;
    for (LinkedList<int>::Node* n = ids.begin(); n != nullptr; n = n->next) {
        const Task* t = store.find(n->data);
        if (t != nullptr && t->isCompleted()) {
            printReportLine(t);
            count++;
        }
    }
    if (count == 0) std::cout << "  (none)\n";

    std::cout << "\nPending (not completed yet):\n";
    count = 0;
    for (LinkedList<int>::Node* n = ids.begin(); n != nullptr; n = n->next) {
        const Task* t = store.find(n->data);
        if (t != nullptr && !t->isCompleted()) {
            printReportLine(t);
            count++;
        }
    }
    if (count == 0) std::cout << "  (none)\n";

    std::cout << "\nAvailable now (all prerequisites completed):\n";
    LinkedList<int> ready = graph.readyTasks(store);
    for (LinkedList<int>::Node* n = ready.begin(); n != nullptr; n = n->next) {
        const Task* t = store.find(n->data);
        if (t != nullptr) {
            printReportLine(t);
        }
    }
    if (ready.isEmpty()) std::cout << "  (none)\n";
}

// Feature 19: completed duration / total duration * 100. O(n)
double completionPercent(const TaskStore& store) {
    int totalDays = 0;
    int doneDays = 0;
    LinkedList<int> ids = store.allIds();
    for (LinkedList<int>::Node* n = ids.begin(); n != nullptr; n = n->next) {
        const Task* t = store.find(n->data);
        if (t == nullptr) {
            continue;
        }
        totalDays += t->duration;
        if (t->isCompleted()) {
            doneDays += t->duration;
        }
    }
    if (totalDays == 0) {
        return 0.0;
    }
    return doneDays * 100.0 / totalDays;
}

// Feature 17: full report = counts + percent + warnings + critical path.
void progressReport(const TaskStore& store, const DependencyGraph& graph) {
    int total = 0;
    int completed = 0;
    int inProgress = 0;
    int pending = 0;
    LinkedList<int> ids = store.allIds();
    for (LinkedList<int>::Node* n = ids.begin(); n != nullptr; n = n->next) {
        const Task* t = store.find(n->data);
        if (t == nullptr) {
            continue;
        }
        total++;
        if (t->status == Status::COMPLETED) completed++;
        else if (t->status == Status::IN_PROGRESS) inProgress++;
        else pending++;
    }

    std::cout << "\n========== PROJECT PROGRESS REPORT ==========\n";
    std::cout << "Date        : " << Date::today().toString() << "\n";
    std::cout << "Tasks       : " << total << "\n";
    std::cout << "Completed   : " << completed << "\n";
    std::cout << "In progress : " << inProgress << "\n";
    std::cout << "Pending     : " << pending << "\n";
    std::cout << "Complete    : " << std::fixed << std::setprecision(1)
              << completionPercent(store) << "% (by duration)\n";

    deadlineWarnings(store, 3);

    LinkedList<int> path;
    int days = Scheduler::criticalPath(store, graph, path);
    std::cout << "\nCritical path: ";
    if (days < 0) {
        std::cout << "not available (circular dependency)\n";
    } else if (path.isEmpty()) {
        std::cout << "no tasks yet\n";
    } else {
        for (LinkedList<int>::Node* n = path.begin(); n != nullptr; n = n->next) {
            std::cout << n->data;
            if (n->next != nullptr) std::cout << " -> ";
        }
        std::cout << "  (" << days << " day(s))\n";
    }
    std::cout << "=============================================\n";
}

}
