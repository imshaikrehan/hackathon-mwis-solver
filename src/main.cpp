#include <iostream>
#include <vector>
#include <algorithm>
#include "graph.h"
#include "solution.h"
#include "greedy.h"
#include "local_search.h"
#include "annealing.h"
#include "utils.h"

int main() {
    fast_io();
    Timer timer;

    int N;
    long long M;
    if (!(std::cin >> N >> M)) return 0;

    std::vector<long long> weights(N + 1);
    for (int i = 1; i <= N; ++i) {
        std::cin >> weights[i];
    }

    Graph graph(N, M);
    graph.set_weights(weights);

    for (long long i = 0; i < M; ++i) {
        int u, v;
        std::cin >> u >> v;
        graph.add_edge(u, v);
    }

    // Phase 1: Structural Analysis
    auto components = graph.get_connected_components();
    // std::cerr << "Number of components: " << components.size() << std::endl;

    Solution final_sol(N);
    for (const auto& component_nodes : components) {
        // For very small components, greedy is often optimal
        // For larger ones, we can use the full pipeline
        // (Simplified for now: just solve the whole graph if only 1 component)
    }

    // Phase 2: Greedy Seeds
    Solution best_sol = GreedySolver::solve(graph);
    LocalSearch::hill_climb(best_sol, graph);

    // Try a few randomized greedy seeds if time permits
    for (int i = 0; i < 5; ++i) {
        Solution seed = GreedySolver::solve_randomized(graph, 0.2);
        LocalSearch::hill_climb(seed, graph);
        if (seed.total_score > best_sol.total_score) {
            best_sol = seed;
        }
    }

/**
 * Phase 3: Simulated Annealing
 * "The journey of a thousand miles begins with a single step... 
 * or in our case, a single probabilistic swap."
 * Reserve some time for output and final steps.
 */
    double time_limit = 285.0; // 4 minutes 45 seconds
    AnnealingSolver::solve(best_sol, graph, timer, time_limit);

    // Final output
    std::cout << best_sol.total_score << "\n";
    std::vector<int> selected_indices;
    for (int i = 1; i <= N; ++i) {
        if (best_sol.selected[i]) {
            selected_indices.push_back(i);
        }
    }

    for (size_t i = 0; i < selected_indices.size(); ++i) {
        std::cout << selected_indices[i] << (i == selected_indices.size() - 1 ? "" : " ");
    }
    std::cout << std::endl;

    return 0;
}
