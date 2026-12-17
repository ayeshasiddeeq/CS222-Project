// OWNER: Member B   (Features 5-10)
// Directed graph, adjacency lists. Edge prereq -> dependent (see Task.h).
#pragma once
#include "../common/Task.h"
#include "../ds/LinkedList.h"

class TaskStore;

class DependencyGraph {
public:
    DependencyGraph();
    ~DependencyGraph();

    void addTask(int id);                         // add vertex
    // Removes vertex and all its edges; returns the removed edges (UndoManager needs them).
    LinkedList<Edge> removeTask(int id);

    // Returns false if either id is missing, the edge exists, or it would create a cycle.
    bool addDependency(int prereqId, int dependentId);
    bool removeDependency(int prereqId, int dependentId);
    bool wouldCreateCycle(int prereqId, int dependentId) const;   // DFS reachability

    LinkedList<int> prerequisitesOf(int id) const;  // direct, incoming edges
    LinkedList<int> dependentsOf(int id) const;     // direct, outgoing edges
    LinkedList<int> allDependents(int id) const;    // Feature 8: direct + indirect (BFS with LinkedQueue)

    bool hasCycle() const;                          // Feature 9: DFS with white/grey/black colours
    // Feature 10: Kahn's algorithm (ArrayQueue). Returns false if a cycle stops it.
    bool topologicalOrder(LinkedList<int>& order) const;
    // Feature 7: not completed + every prerequisite completed
    LinkedList<int> readyTasks(const TaskStore& store) const;

    bool canReach(int from, int target, bool* visited) const;
    bool dfsFindCycle(int id, int* colour) const;

    void display(const TaskStore& store) const;     // Feature 6
    LinkedList<Edge> getAllEdges() const;           // used by FileManager::save
    void clear();

private:
    struct Vertex {
        bool used = false;
        LinkedList<int> outEdge;
        LinkedList<int> inEdge;
    };
    Vertex* vertices = nullptr;
    int capacity = 0;
    int vertexCount = 0;

    Vertex* findVertex(int id) const;
    void grow(int minCapacity);

    DependencyGraph(const DependencyGraph&) = delete;
    DependencyGraph& operator=(const DependencyGraph&) = delete;
};
