// SHARED FILE - change only with agreement from both members.
// One record per undoable action. Member A owns the undo stack,
// but Member B pushes ADD_DEPENDENCY / REMOVE_DEPENDENCY records too.
#pragma once
#include "Task.h"
#include "../ds/LinkedList.h"

enum class OpType {
    ADD_TASK,
    DELETE_TASK,
    UPDATE_TASK,          // includes status changes
    ADD_DEPENDENCY,
    REMOVE_DEPENDENCY
};

struct Operation {
    OpType type = OpType::ADD_TASK;
    Task before;                  // task state before the change (DELETE/UPDATE)
    Task after;                   // task state after the change (ADD/UPDATE)
    Edge edge;                    // for ADD/REMOVE_DEPENDENCY
    LinkedList<Edge> removedEdges; // for DELETE_TASK: edges that were removed with the task
};
