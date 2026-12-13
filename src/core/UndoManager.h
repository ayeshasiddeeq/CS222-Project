// OWNER: Member A   (Feature 20)
// Every module that changes data calls record(...) AFTER a successful change.
// undo() pops the last Operation and reverses it.
#pragma once
#include "../common/Operation.h"
#include "../ds/LinkedStack.h"

class TaskStore;
class ProjectTree;
class DependencyGraph;

class UndoManager {
public:
    void record(const Operation& op);                // O(1)
    // Reverses the most recent operation. Returns false if nothing to undo.
    bool undo(TaskStore& store, ProjectTree& tree, DependencyGraph& graph);
    bool canUndo() const;
    void clear();                                    // e.g. after loading a file
    // Optional: limit history to N operations.

private:
    LinkedStack<Operation> history;
};
