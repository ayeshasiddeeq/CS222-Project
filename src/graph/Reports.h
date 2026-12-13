// OWNER: Member A   (Features 16-19) - lives in graph/ because it reads the graph
#pragma once

class TaskStore;
class DependencyGraph;

namespace Reports {
    // Feature 16: overdue tasks, and tasks due within `withinDays` days (not completed).
    void deadlineWarnings(const TaskStore& store, int withinDays = 3);
    // Feature 18: completed / pending / available-now lists.
    void statusLists(const TaskStore& store, const DependencyGraph& graph);
    // Feature 19: completed duration / total duration * 100 (or by count, document which).
    double completionPercent(const TaskStore& store);
    // Feature 17: full report = counts + percent + warnings + critical path.
    void progressReport(const TaskStore& store, const DependencyGraph& graph);
}
