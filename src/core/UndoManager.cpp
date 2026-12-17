// OWNER: Member A
#include "UndoManager.h"
#include "TaskStore.h"
#include "ProjectTree.h"
#include "../graph/DependencyGraph.h"

void UndoManager::record(const Operation& op) { history.push(op); }

bool UndoManager::undo(TaskStore& store, ProjectTree& tree, DependencyGraph& graph) {
    Operation op;
    if (!history.pop(op)) return false;
    switch (op.type) {
        case OpType::ADD_TASK:
            // the task was added, so remove it everywhere
            graph.removeTask(op.after.id);
            tree.removeNode(op.after.id);
            store.removeTask(op.after.id);
            break;

        case OpType::DELETE_TASK:
            // the task was deleted, so put it back with the same id...
            store.restoreTask(op.before);
            tree.addNode(op.before.id, op.before.parentId);
            graph.addTask(op.before.id);
            // ...and put back every dependency it had
            for (LinkedList<Edge>::Node* n = op.removedEdges.begin(); n != nullptr; n = n->next) {
                graph.addDependency(n->data.from, n->data.to);
            }
            break;

        case OpType::UPDATE_TASK:
            // put the old copy of the task back
            store.updateTask(op.before);
            if (op.before.parentId != op.after.parentId) {
                tree.moveNode(op.before.id, op.before.parentId);
            }
            break;

        case OpType::ADD_DEPENDENCY:
            graph.removeDependency(op.edge.from, op.edge.to);
            break;

        case OpType::REMOVE_DEPENDENCY:
            graph.addDependency(op.edge.from, op.edge.to);
            break;
        default:
            break;
    }
    return true;
}

bool UndoManager::canUndo() const { return !history.isEmpty(); }
void UndoManager::clear() { Operation op; while (history.pop(op)) {} }
