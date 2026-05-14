#include "preprocess.h"
#include <iostream>

void Preprocessor::apply_rules(Graph& graph, Solution& forced_sol) {
    bool changed = true;
    while (changed) {
        changed = false;
        if (remove_isolated(graph, forced_sol)) changed = true;
        if (fold_pendant(graph, forced_sol)) changed = true;
        // Dominance is O(N*deg^2), so we only run it for small degrees
    }
}

bool Preprocessor::remove_isolated(Graph& graph, Solution& forced_sol) {
    bool removed = false;
    for (int i = 1; i <= graph.N; ++i) {
        if (!forced_sol.selected[i] && forced_sol.blocked_count[i] == 0 && graph.adj[i].empty()) {
            forced_sol.add_vertex(i, graph.adj, graph.weights);
            removed = true;
        }
    }
    return removed;
}

bool Preprocessor::fold_pendant(Graph& graph, Solution& forced_sol) {
    bool changed = false;
    for (int i = 1; i <= graph.N; ++i) {
        if (!forced_sol.selected[i] && forced_sol.blocked_count[i] == 0 && graph.adj[i].size() == 1) {
            int neighbor = graph.adj[i][0];
            if (graph.weights[i] >= graph.weights[neighbor]) {
                // If weight of leaf >= weight of its neighbor, always pick leaf
                forced_sol.add_vertex(i, graph.adj, graph.weights);
                changed = true;
            }
        }
    }
    return changed;
}
