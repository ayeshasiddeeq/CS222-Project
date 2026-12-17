// OWNER: Member B
#include "DependencyGraph.h"
#include "../core/TaskStore.h"
#include "../ds/LinkedQueue.h"
#include "../ds/ArrayQueue.h"
#include <iostream>

DependencyGraph::DependencyGraph() {}
DependencyGraph::~DependencyGraph() { clear(); }
DependencyGraph::Vertex* DependencyGraph::findVertex(int id) const {
    if (id <= 0 || id >= capacity) {
        return nullptr;
    }
    return &vertices[id];
}
void DependencyGraph::addTask(int id) {
    if (id <= 0) {
        return;
    }
    if (id >= capacity) {
        grow(id + 1);
    }
    if (!vertices[id].used) {
        vertices[id].used = true;
        vertexCount++;
    }
}
LinkedList<Edge> DependencyGraph::removeTask(int id) {
    LinkedList<Edge> removed;
    Vertex* v = findVertex(id);
    if (v == nullptr) {
        return removed;
    }
    for (LinkedList<int>::Node* n = v->outEdge.begin(); n != nullptr; n = n->next) {
        Edge e;
        e.from = id;
        e.to = n->data;
        removed.pushBack(e);
        findVertex(n->data)->inEdge.remove(id);
    }
    for (LinkedList<int>::Node* n = v->inEdge.begin(); n != nullptr; n = n->next) {
        Edge e;
        e.from = n->data;
        e.to = id;
        removed.pushBack(e);
        findVertex(n->data)->outEdge.remove(id);
    }

    v->outEdge.clear();
    v->inEdge.clear();
    v->used = false;
    vertexCount--;
    return removed;
}
bool DependencyGraph::addDependency(int p, int d) {
    if (p == d) {
        return false;                  // a task cannot depend on itself
    }
    Vertex* pre = findVertex(p);
    Vertex* dep = findVertex(d);
    if (pre == nullptr || dep == nullptr) {
        return false;                  // one of the tasks does not exist
    }
    if (pre->outEdge.contains(d)) {
        return false;                  // edge is already there
    }
    if (wouldCreateCycle(p, d)) {
        return false;                  // would make a circular dependency
    }
    pre->outEdge.pushBack(d);
    dep->inEdge.pushBack(p);
    return true;
}
bool DependencyGraph::removeDependency(int p, int d) {
    Vertex* pre = findVertex(p);
    Vertex* dep = findVertex(d);
    if (pre == nullptr || dep == nullptr) {
        return false;
    }
    if (!pre->outEdge.remove(d)) {
        return false;
    }
    dep->inEdge.remove(p);
    return true;
}
bool DependencyGraph::wouldCreateCycle(int p, int d) const {
    if (p == d) {
        return true;
    }
    if (findVertex(p) == nullptr || findVertex(d) == nullptr) {
        return false;
    }
    bool* visited = new bool[capacity];
    for (int i = 0; i < capacity; i++) {
        visited[i] = false;
    }
    bool result = canReach(d, p, visited);
    delete[] visited;
    return result;
}
LinkedList<int> DependencyGraph::prerequisitesOf(int id) const {
    Vertex* v = findVertex(id);
    if (v == nullptr) {
        return LinkedList<int>();
    }
    return v->inEdge;
}
LinkedList<int> DependencyGraph::dependentsOf(int id) const {
    Vertex* v = findVertex(id);
    if (v == nullptr) {
        return LinkedList<int>();
    }
    return v->outEdge;
}
LinkedList<int> DependencyGraph::allDependents(int id) const {
    LinkedList<int> result;
    if (findVertex(id) == nullptr) {
        return result;
    }

    bool* visited = new bool[capacity];
    for (int i = 0; i < capacity; i++) {
        visited[i] = false;
    }

    LinkedQueue<int> queue;
    queue.enqueue(id);
    visited[id] = true;

    int current;
    while (queue.dequeue(current)) {
        Vertex* v = findVertex(current);
        for (LinkedList<int>::Node* n = v->outEdge.begin(); n != nullptr; n = n->next) {
            int next = n->data;
            if (!visited[next]) {
                visited[next] = true;
                result.pushBack(next);
                queue.enqueue(next);
            }
        }
    }

    delete[] visited;
    return result;
}
bool DependencyGraph::canReach(int from, int target, bool* visited) const {
    if (from == target) {
        return true;
    }
    visited[from] = true;
    Vertex* v = findVertex(from);
    for (LinkedList<int>::Node* n = v->outEdge.begin(); n != nullptr; n = n->next) {
        if (!visited[n->data] && canReach(n->data, target, visited)) {
            return true;
        }
    }
    return false;
}
bool DependencyGraph::dfsFindCycle(int id, int* colour) const {
    colour[id] = 1;   // grey: we are exploring this task now
    Vertex* v = findVertex(id);
    for (LinkedList<int>::Node* n = v->outEdge.begin(); n != nullptr; n = n->next) {
        int next = n->data;
        if (colour[next] == 1) {
            return true;                       // back to a grey task: cycle
        }
        if (colour[next] == 0 && dfsFindCycle(next, colour)) {
            return true;
        }
    }
    colour[id] = 2;   // black: finished, no cycle through here
    return false;
}

bool DependencyGraph::hasCycle() const {
    int* colour = new int[capacity];
    for (int i = 0; i < capacity; i++) {
        colour[i] = 0;   // white
    }
    bool found = false;
    for (int id = 1; id < capacity && !found; id++) {
        if (vertices[id].used && colour[id] == 0) {
            found = dfsFindCycle(id, colour);
        }
    }
    delete[] colour;
    return found;
}
bool DependencyGraph::topologicalOrder(LinkedList<int>& order) const {
    order.clear();
    if (vertexCount == 0) {
        return true;
    }

    // in-degree = number of prerequisites still waiting
    int* inDegree = new int[capacity];
    ArrayQueue<int> queue;
    for (int id = 0; id < capacity; id++) {
        inDegree[id] = 0;
        if (vertices[id].used) {
            inDegree[id] = vertices[id].inEdge.size();
            if (inDegree[id] == 0) {
                queue.enqueue(id);       // no prerequisites: can go first
            }
        }
    }

    int current;
    while (queue.dequeue(current)) {
        order.pushBack(current);
        Vertex* v = findVertex(current);
        for (LinkedList<int>::Node* n = v->outEdge.begin(); n != nullptr; n = n->next) {
            inDegree[n->data]--;
            if (inDegree[n->data] == 0) {
                queue.enqueue(n->data);
            }
        }
    }

    delete[] inDegree;
    return order.size() == vertexCount;   // fewer = some tasks are in a cycle
}
LinkedList<int> DependencyGraph::readyTasks(const TaskStore& store) const {
    LinkedList<int> ready;
    for (int id = 1; id < capacity; id++) {
        if (!vertices[id].used) {
            continue;
        }
        const Task* t = store.find(id);
        if (t == nullptr || t->isCompleted()) {
            continue;
        }

        bool allDone = true;
        for (LinkedList<int>::Node* n = vertices[id].inEdge.begin(); n != nullptr; n = n->next) {
            const Task* pre = store.find(n->data);
            if (pre != nullptr && !pre->isCompleted()) {
                allDone = false;
                break;
            }
        }
        if (allDone) {
            ready.pushBack(id);
        }
    }
    return ready;
}

void DependencyGraph::clear() {
    delete[] vertices;     // each Vertex's lists free their own nodes
    vertices = nullptr;
    capacity = 0;
    vertexCount = 0;
}
void DependencyGraph::grow(int minCapacity) {
    int newCapacity = (capacity == 0) ? 16 : capacity;
    while (newCapacity < minCapacity) {
        newCapacity = newCapacity * 2;
    }
    Vertex* bigger = new Vertex[newCapacity];
    for (int i = 0; i < capacity; i++) {
        bigger[i] = vertices[i];
    }
    delete[] vertices;
    vertices = bigger;
    capacity = newCapacity;
}

void DependencyGraph::display(const TaskStore& store) const {
    if (vertexCount == 0) {
        std::cout << "No tasks yet.\n";
        return;
    }
    std::cout << "\n--- Dependencies (A -> B means A must finish before B) ---\n";
    bool foundAny = false;
    for (int id = 1; id < capacity; id++) {
        if (!vertices[id].used || vertices[id].outEdge.isEmpty()) {
            continue;
        }
        foundAny = true;
        const Task* t = store.find(id);
        std::cout << "[" << id << "] " << (t ? t->title : "?") << "  ->  ";

        bool first = true;
        for (LinkedList<int>::Node* n = vertices[id].outEdge.begin(); n != nullptr; n = n->next) {
            const Task* d = store.find(n->data);
            if (!first) {
                std::cout << ", ";
            }
            std::cout << "[" << n->data << "] " << (d ? d->title : "?");
            first = false;
        }
        std::cout << "\n";
    }
    if (!foundAny) {
        std::cout << "No dependencies added yet.\n";
    }
}


LinkedList<Edge> DependencyGraph::getAllEdges() const {
    LinkedList<Edge> edges;
    for (int id = 1; id < capacity; id++) {
        if (!vertices[id].used) {
            continue;
        }
        for (LinkedList<int>::Node* n = vertices[id].outEdge.begin(); n != nullptr; n = n->next) {
            Edge e;
            e.from = id;
            e.to = n->data;
            edges.pushBack(e);
        }
    }
    return edges;
}
