# Task Dependency Manager (CS-222 DSA Semester Project)

A C++ console application to organise projects and tasks, track dependencies between
them, detect circular dependencies, find a valid execution order and the critical path,
and report progress. Data is saved to text files in `data/`.

## Build and run

```bash
make            # or: g++ -std=c++17 -Wall -Isrc src/*.cpp src/*/*.cpp -o tdm
./tdm           # Windows: tdm.exe
```

To start with demo data: copy `data/sample/tasks.txt` and `data/sample/dependencies.txt` into `data/`.

## Code layout

| Folder | What is in it | Owner |
|---|---|---|
| `src/common/` | `Task`, `Date`, `Edge`, `Operation` - the shared contract | Both (change by agreement) |
| `src/ds/` | Our own data structures: linked list, hash map, stacks, queues, min-heap | `LinkedList` shared, rest split |
| `src/core/` | Task store, project tree, undo, file handling | Member A |
| `src/graph/` | Dependency graph, scheduling (Member B); reports (Member A) | Split by file |
| `src/ui/` | Main menu (`App.cpp`) and one menu file per owner | Split by file |

## Data structures and algorithms used

| Concept | Where |
|---|---|
| Hash map (separate chaining) | `ds/HashMap.h` -> `TaskStore` (find task by id) |
| Singly linked list | `ds/LinkedList.h` -> id lists, adjacency lists |
| Stack (linked list) | `ds/LinkedStack.h` -> undo |
| Stack (array) | `ds/ArrayStack.h` -> critical path / DFS |
| Queue (array, circular) | `ds/ArrayQueue.h` -> topological sort (Kahn) |
| Queue (linked list) | `ds/LinkedQueue.h` -> BFS of indirect dependents |
| Priority queue (binary heap) | `ds/MinHeap.h` -> ready-to-start tasks |
| General tree + recursion | `core/ProjectTree` -> project / subtask hierarchy |
| Directed graph, DFS, BFS | `graph/DependencyGraph` -> cycles, topo sort, dependents |
| Merge sort / insertion sort | `graph/Scheduler` -> sort by priority, deadline, duration |
| Linear search | `TaskStore::searchByTitle` |
| File handling | `core/FileManager` |

## Team

| Member | Modules |
|---|---|
| Member A | Tasks, hierarchy tree, reports, undo, file I/O, user roles |
| Member B | Dependency graph, cycles, topological sort, priority queue, sorting, critical path |
