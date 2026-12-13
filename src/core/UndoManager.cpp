// OWNER: Member A
#include "UndoManager.h"
#include "TaskStore.h"
#include "ProjectTree.h"
#include "../graph/DependencyGraph.h"

void UndoManager::record(const Operation& op) { history.push(op); }

bool UndoManager::undo(TaskStore& store, ProjectTree& tree, DependencyGraph& graph) {
    Operation op;
    if (!history.pop(op)) return false;
    // TODO(A): switch (op.type)
    //   ADD_TASK          -> store.removeTask(op.after.id); tree.removeNode; graph.removeTask
    //   DELETE_TASK       -> store.restoreTask(op.before); tree.addNode; graph.addTask;
    //                        re-add every edge in op.removedEdges
    //   UPDATE_TASK       -> store.updateTask(op.before) (+ tree.moveNode if parent changed)
    //   ADD_DEPENDENCY    -> graph.removeDependency(op.edge.from, op.edge.to)
    //   REMOVE_DEPENDENCY -> graph.addDependency(op.edge.from, op.edge.to)
    (void)store; (void)tree; (void)graph;
    return true;
}

bool UndoManager::canUndo() const { return !history.isEmpty(); }
void UndoManager::clear() { Operation op; while (history.pop(op)) {} }
