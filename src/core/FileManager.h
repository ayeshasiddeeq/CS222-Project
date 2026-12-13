// OWNER: Member A   (File handling)
// File formats (pipe separated, one record per line):
//   data/tasks.txt         id|title|description|priority|DD/MM/YYYY or -|duration|status(0/1/2)|parentId
//   data/dependencies.txt  prereqId|dependentId
// First line of tasks.txt: NEXT_ID|<n>
// Titles/descriptions must not contain '|' (strip it on input).
#pragma once
#include <string>

class TaskStore;
class ProjectTree;
class DependencyGraph;

class FileManager {
public:
    explicit FileManager(const std::string& dataDir = "data");
    bool save(const TaskStore& store, const DependencyGraph& graph) const;
    // Loads tasks, then rebuilds tree and graph from them.
    bool load(TaskStore& store, ProjectTree& tree, DependencyGraph& graph) const;

private:
    std::string dir;
};
