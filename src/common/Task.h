// SHARED FILE - the contract between both members.
// Change only through a PR that BOTH members approve (see docs/WORKFLOW.md).
#pragma once
#include <string>
#include "Date.h"

enum class Status { PENDING = 0, IN_PROGRESS = 1, COMPLETED = 2 };

inline const char* statusToString(Status s) {
    switch (s) {
        case Status::PENDING:     return "Pending";
        case Status::IN_PROGRESS: return "In progress";
        case Status::COMPLETED:   return "Completed";
    }
    return "?";
}

struct Task {
    int id = 0;                 // unique, assigned by TaskStore, never reused
    std::string title;
    std::string description;
    int priority = 3;           // 1 = highest ... 5 = lowest
    Date deadline;
    int duration = 1;           // estimated duration in days (used by critical path)
    Status status = Status::PENDING;
    int parentId = 0;           // 0 = top-level project, otherwise id of parent task

    bool isCompleted() const { return status == Status::COMPLETED; }
};

// Dependency direction used EVERYWHERE in this project:
//   addDependency(prereqId, dependentId)  means  "prereq must finish before dependent"
//   Edge in the graph:  prereqId  --->  dependentId
struct Edge {
    int from = 0;   // prerequisite
    int to = 0;     // dependent
};

inline bool operator==(const Edge& a, const Edge& b) { return a.from == b.from && a.to == b.to; }
