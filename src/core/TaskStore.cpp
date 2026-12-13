// OWNER: Member A
#include "TaskStore.h"
#include <iostream>

int TaskStore::addTask(Task t) {
    // TODO(A): t.id = nextId++; tasks.put(t.id, t); ids.pushBack(t.id);
    (void)t;
    return 0;
}

void TaskStore::restoreTask(const Task& t) {
    // TODO(A): put back with same id; keep nextId > t.id
    (void)t;
}

bool TaskStore::removeTask(int id) { (void)id; return false; /* TODO(A) */ }
bool TaskStore::updateTask(const Task& t) { (void)t; return false; /* TODO(A) */ }
Task* TaskStore::find(int id) { return tasks.get(id); }
const Task* TaskStore::find(int id) const { return tasks.get(id); }
bool TaskStore::exists(int id) const { return tasks.contains(id); }

LinkedList<int> TaskStore::searchByTitle(const std::string& text) const {
    LinkedList<int> result;
    (void)text; // TODO(A)
    return result;
}

LinkedList<int> TaskStore::allIds() const { return ids; }
int TaskStore::count() const { return ids.size(); }

void TaskStore::printTask(int id) const {
    const Task* t = find(id);
    if (!t) { std::cout << "Task " << id << " not found.\n"; return; }
    // TODO(A): print all fields nicely
    std::cout << "[" << t->id << "] " << t->title << "\n";
}

void TaskStore::clear() { /* TODO(A) */ }
