// OWNER: Member B   (Features 13-15)
#pragma once
#include "../ds/LinkedList.h"

class TaskStore;
class DependencyGraph;

enum class SortKey { PRIORITY, DEADLINE, DURATION };

namespace Scheduler {
    // Feature 13: push every ready task into a MinHeap, pop in order and print.
    void showReadyQueue(const TaskStore& store, const DependencyGraph& graph);

    // Feature 14: copy tasks to an array, sort with Merge Sort (and/or Insertion Sort for
    // small n, to compare in the report), print the result.
    void showSorted(const TaskStore& store, SortKey key);

    // Feature 15: longest path through the DAG using durations (topological order + DP).
    // Fills path with task ids in order, returns total duration, or -1 if graph has a cycle.
    int criticalPath(const TaskStore& store, const DependencyGraph& graph, LinkedList<int>& path);
}
