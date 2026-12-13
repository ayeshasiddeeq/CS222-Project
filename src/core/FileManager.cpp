// OWNER: Member A
#include "FileManager.h"
#include "TaskStore.h"
#include "ProjectTree.h"
#include "../graph/DependencyGraph.h"
#include <fstream>

FileManager::FileManager(const std::string& dataDir) : dir(dataDir) {}

bool FileManager::save(const TaskStore& store, const DependencyGraph& graph) const {
    // TODO(A): write tasks.txt from store.allIds(); write dependencies.txt from graph.getAllEdges()
    (void)store; (void)graph;
    return false;
}

bool FileManager::load(TaskStore& store, ProjectTree& tree, DependencyGraph& graph) const {
    // TODO(A): store.clear(); read tasks -> store.restoreTask; tree.rebuild(store);
    //          graph.clear(); graph.addTask(id) for each task; graph.addDependency for each line
    //          Missing files = first run, not an error.
    (void)store; (void)tree; (void)graph;
    return false;
}
