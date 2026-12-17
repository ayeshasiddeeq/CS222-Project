// Holds every task. Lookup by id uses HashMap; ids are also kept in a LinkedList
// so other modules can loop over all tasks.
#pragma once
#include <string>
#include "../common/Task.h"
#include "../ds/HashMap.h"
#include "../ds/LinkedList.h"

class TaskStore {
public:
    // Assigns a new id to t, stores it, returns the id.          avg O(1)
    int addTask(Task t);
    // Re-insert a task keeping its existing id (used by undo and file loading).
    void restoreTask(const Task& t);
    bool removeTask(int id);                                       // O(n) because of id list
    bool updateTask(const Task& t);                                // avg O(1)
    Task* find(int id);                                            // avg O(1), nullptr if missing
    const Task* find(int id) const;
    bool exists(int id) const;

    // Linear search, case-insensitive substring on title.         O(n)
    LinkedList<int> searchByTitle(const std::string& text) const;

    LinkedList<int> allIds() const;                                // copy of id list
    int count() const;
    void printTask(int id) const;                                  // Feature 4: detailed info
    void printSummary(int id) const;                               // Feature 4: one-line info for lists
    void clear();

    int peekNextId() const { return nextId; }
    void setNextId(int n) { nextId = n; }                          // used by FileManager

private:
    HashMap<int, Task> tasks;
    LinkedList<int> ids;
    int nextId = 1;
};