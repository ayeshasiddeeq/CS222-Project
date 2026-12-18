# Task Dependency Manager

Our DSA (CS-222) semester project. It is a C++ console program for managing
tasks in a project. You can add tasks and subtasks, set which tasks depend on
others, see which tasks are ready to start, find a valid order to do them,
find the critical path, and see a progress report. Data is saved in text files.

## How to run

Open the folder in CLion and run `tdm`. Set the working directory to the
project folder so it can find the `data` folder.

To try it with example data, copy the two files from `data/sample/` into `data/`.

## Data structures we used

- Hash map: storing tasks by ID
- Linked list: task lists and graph adjacency lists
- Stack (linked list): undo
- Stack (array): critical path
- Queue (array): topological sort (Kahn's algorithm)
- Queue (linked list): BFS to find all dependent tasks
- Min-heap: priority queue of ready tasks
- Tree: projects and subtasks
- Graph with DFS and BFS: dependencies and cycle detection
- Merge sort and insertion sort: sorting tasks

## Team

- Ayesha: dependency graph, cycle detection, topological sort, priority queue,
  sorting, critical path
- Aqsa Akbar: tasks, project hierarchy, reports, undo, file saving, user roles
