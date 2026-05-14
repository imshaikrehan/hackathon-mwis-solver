#include "local_search.h"
#include <vector>

bool LocalSearch::apply_1_1_swaps(Solution& sol, const Graph& graph) {
    bool improved = false;
    for (int u = 1; u <= graph.N; ++u) {
        if (sol.selected[u]) {
            int best_v = -1;
            long long max_weight = graph.weights[u];
            
            for (int v : graph.adj[u]) {
                if (sol.blocked_count[v] == 1 && graph.weights[v] > max_weight) {
                    max_weight = graph.weights[v];
                    best_v = v;
                }
            }
            
            if (best_v != -1) {
                sol.remove_vertex(u, graph.adj, graph.weights);
                sol.add_vertex(best_v, graph.adj, graph.weights);
                improved = true;
            }
        }
    }
    return improved;
}

bool LocalSearch::apply_1_2_swaps(Solution& sol, const Graph& graph) {
    bool improved = false;
    for (int u = 1; u <= graph.N; ++u) {
        if (sol.selected[u]) {
            std::vector<int> candidates;
            for (int v : graph.adj[u]) {
                if (sol.blocked_count[v] == 1) { // Only u blocks v
                    candidates.push_back(v);
                }
            }
            
            // Try pairs of candidates
            bool pair_found = false;
            for (size_t i = 0; i < candidates.size() && !pair_found; ++i) {
                for (size_t j = i + 1; j < candidates.size(); ++j) {
                    int v1 = candidates[i];
                    int v2 = candidates[j];
                    
                    // Check if v1 and v2 conflict
                    bool conflict = false;
                    for (int neighbor : graph.adj[v1]) {
                        if (neighbor == v2) {
                            conflict = true;
                            break;
                        }
                    }
                    
                    if (!conflict && graph.weights[v1] + graph.weights[v2] > graph.weights[u]) {
                        sol.remove_vertex(u, graph.adj, graph.weights);
                        sol.add_vertex(v1, graph.adj, graph.weights);
                        sol.add_vertex(v2, graph.adj, graph.weights);
                        improved = true;
                        pair_found = true;
                        break;
                    }
                }
            }
        }
    }
    return improved;
}

void LocalSearch::hill_climb(Solution& sol, const Graph& graph) {
    bool changed = true;
    while (changed) {
        changed = false;
        if (apply_1_1_swaps(sol, graph)) changed = true;
        if (apply_1_2_swaps(sol, graph)) changed = true;
    }
}
