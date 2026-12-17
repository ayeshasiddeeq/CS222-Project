// OWNER: Member A
#include "TaskStore.h"
#include <iostream>

// Feature 1: add a task. The store gives it the next free id. Average O(1)
int TaskStore::addTask(Task t) {
    t.id = nextId;
    nextId++;
    tasks.put(t.id, t);
    ids.pushBack(t.id);
    return t.id;
}

// Puts a task back with the id it already has (used by undo and file loading).
void TaskStore::restoreTask(const Task& t) {
    if (!tasks.contains(t.id)) {
        ids.pushBack(t.id);
    }
    tasks.put(t.id, t);

    // make sure a new task never gets an id that is already used
    if (t.id >= nextId) {
        nextId = t.id + 1;
    }
}

// Feature 1: delete a task. O(n) because the id has to be removed from the list too.
bool TaskStore::removeTask(int id) {
    if (!tasks.contains(id)) {
        return false;
    }
    tasks.remove(id);
    ids.remove(id);
    return true;
}

// Feature 1/2/3: replace the stored task that has the same id. Average O(1)
bool TaskStore::updateTask(const Task& t) {
    if (!tasks.contains(t.id)) {
        return false;
    }
    tasks.put(t.id, t);   // put() overwrites the old value
    return true;
}
Task* TaskStore::find(int id) { return tasks.get(id); }
const Task* TaskStore::find(int id) const { return tasks.get(id); }
bool TaskStore::exists(int id) const { return tasks.contains(id); }

// Helper: returns a lowercase copy of a string (used for searching).
static std::string toLower(const std::string& text) {
    std::string result = text;
    for (int i = 0; i < (int)result.size(); i++) {
        if (result[i] >= 'A' && result[i] <= 'Z') {
            result[i] = result[i] - 'A' + 'a';
        }
    }
    return result;
}

// Feature 1: linear search. Returns the ids of every task whose title
// contains the text (not case sensitive). O(n)
LinkedList<int> TaskStore::searchByTitle(const std::string& text) const {
    LinkedList<int> result;
    std::string lowerText = toLower(text);

    for (LinkedList<int>::Node* n = ids.begin(); n != nullptr; n = n->next) {
        const Task* t = find(n->data);
        if (t != nullptr && toLower(t->title).find(lowerText) != std::string::npos) {
            result.pushBack(t->id);
        }
    }
    return result;
}

LinkedList<int> TaskStore::allIds() const { return ids; }
int TaskStore::count() const { return ids.size(); }

// Feature 4: print every detail of one task.
void TaskStore::printTask(int id) const {
    const Task* t = find(id);
    if (t == nullptr) {
        std::cout << "Task " << id << " not found.\n";
        return;
    }

    std::cout << "----------------------------------------\n";
    std::cout << "ID          : " << t->id << "\n";
    std::cout << "Title       : " << t->title << "\n";
    std::cout << "Description : " << (t->description.empty() ? "-" : t->description) << "\n";
    std::cout << "Priority    : " << t->priority << " (1 = highest, 5 = lowest)\n";
    std::cout << "Duration    : " << t->duration << " day(s)\n";
    std::cout << "Status      : " << statusToString(t->status) << "\n";

    std::cout << "Deadline    : " << t->deadline.toString();
    if (t->deadline.isSet() && !t->isCompleted()) {
        int daysLeft = Date::today().daysUntil(t->deadline);
        if (daysLeft < 0) {
            std::cout << "  (overdue by " << -daysLeft << " day(s))";
        } else if (daysLeft == 0) {
            std::cout << "  (due today)";
        } else {
            std::cout << "  (" << daysLeft << " day(s) left)";
        }
    }
    std::cout << "\n";

    std::cout << "Parent      : ";
    if (t->parentId == 0) {
        std::cout << "none (top-level project)\n";
    } else {
        const Task* parent = find(t->parentId);
        if (parent != nullptr) {
            std::cout << "[" << parent->id << "] " << parent->title << "\n";
        } else {
            std::cout << t->parentId << " (missing)\n";
        }
    }
    std::cout << "----------------------------------------\n";
}

// Feature 4: one short line per task, used for lists.
void TaskStore::printSummary(int id) const {
    const Task* t = find(id);
    if (t == nullptr) {
        return;
    }
    std::cout << "[" << t->id << "] " << t->title
              << "  | P" << t->priority
              << " | due " << t->deadline.toString()
              << " | " << statusToString(t->status) << "\n";
}
// Removes every task (used before loading a file).
void TaskStore::clear() {
    tasks.clear();
    ids.clear();
    nextId = 1;
}
