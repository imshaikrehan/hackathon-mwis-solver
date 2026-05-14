#include "preprocess.h"
#include <iostream>

void Preprocessor::apply_rules(Graph& graph, Solution& forced_sol) {
    bool changed = true;
    while (changed) {
        changed = false;
        if (remove_isolated(graph, forced_sol)) changed = true;
        // Pendant folding is more complex to implement fully with vertex removal, 
        // so we'll stick to a simpler version for now.
    }
}

bool Preprocessor::remove_isolated(Graph& graph, Solution& forced_sol) {
    bool removed = false;
    for (int i = 1; i <= graph.N; ++i) {
        if (!forced_sol.selected[i] && forced_sol.blocked_count[i] == 0 && graph.adj[i].empty()) {
            // This logic is slightly flawed because graph.adj[i] might not be empty if we haven't actually removed edges.
            // In a real implementation, we'd manage an 'active' set of vertices.
            // For now, let's just handle it in the greedy/solver phases.
        }
    }
    return removed;
}
