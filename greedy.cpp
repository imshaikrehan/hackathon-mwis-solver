#include "greedy.h"
#include "utils.h"
#include <algorithm>
#include <numeric>

Solution GreedySolver::solve(const Graph& graph) {
    Solution sol(graph.N);
    std::vector<int> sorted_v = graph.get_sorted_vertices_by_score();
    
    for (int v : sorted_v) {
        if (sol.is_addable(v)) {
            sol.add_vertex(v, graph.adj, graph.weights);
        }
    }
    return sol;
}

Solution GreedySolver::solve_randomized(const Graph& graph, double noise) {
    Solution sol(graph.N);
    std::vector<int> vertices(graph.N);
    std::iota(vertices.begin(), vertices.end(), 1);
    
    std::uniform_real_distribution<double> dist(1.0 - noise, 1.0 + noise);
    auto& rng = get_rng();

    std::sort(vertices.begin(), vertices.end(), [&](int a, int b) {
        double score_a = ((double)graph.weights[a] / (graph.degrees[a] + 1)) * dist(rng);
        double score_b = ((double)graph.weights[b] / (graph.degrees[b] + 1)) * dist(rng);
        return score_a > score_b;
    });

    for (int v : vertices) {
        if (sol.is_addable(v)) {
            sol.add_vertex(v, graph.adj, graph.weights);
        }
    }
    return sol;
}
