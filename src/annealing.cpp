#include "annealing.h"
#include <cmath>

void AnnealingSolver::solve(Solution& current_sol, const Graph& graph, const Timer& timer, double time_limit) {
    auto& rng = get_rng();
    std::uniform_real_distribution<double> unit_dist(0.0, 1.0);
    std::uniform_int_distribution<int> vertex_dist(1, graph.N);

    double T = calculate_initial_temp(current_sol, graph);
    double alpha = 0.99995;
    
    Solution best_sol = current_sol;
    
    int iterations = 0;
    int last_improvement = 0;
    while (timer.elapsed() < time_limit) {
        iterations++;
        int v = vertex_dist(rng);
        
        if (current_sol.selected[v]) {
            // REMOVE move
            long long delta = -graph.weights[v];
            if (unit_dist(rng) < std::exp(delta / T)) {
                current_sol.remove_vertex(v, graph.adj, graph.weights);
            }
        } else if (current_sol.blocked_count[v] == 0) {
            // ADD move
            current_sol.add_vertex(v, graph.adj, graph.weights);
            if (current_sol.total_score > best_sol.total_score) {
                best_sol = current_sol;
                last_improvement = iterations;
            }
        } else {
            // SWAP move (remove selected neighbors, add v)
            std::vector<int> selected_neighbors;
            long long neighbor_weight = 0;
            for (int neighbor : graph.adj[v]) {
                if (current_sol.selected[neighbor]) {
                    selected_neighbors.push_back(neighbor);
                    neighbor_weight += graph.weights[neighbor];
                }
            }
            
            long long delta = graph.weights[v] - neighbor_weight;
            if (delta > 0 || unit_dist(rng) < std::exp(delta / T)) {
                for (int neighbor : selected_neighbors) {
                    current_sol.remove_vertex(neighbor, graph.adj, graph.weights);
                }
                current_sol.add_vertex(v, graph.adj, graph.weights);
                if (current_sol.total_score > best_sol.total_score) {
                    best_sol = current_sol;
                    last_improvement = iterations;
                }
            }
        }
        
        T *= alpha;
        
        // Reheating logic: if no improvement for 1M steps, reheat
        if (iterations - last_improvement > 1000000) {
            T = calculate_initial_temp(best_sol, graph) * 0.5;
            current_sol = best_sol; // Restart from best
            last_improvement = iterations;
        }
    }
    
    current_sol = best_sol;
}

double AnnealingSolver::calculate_initial_temp(const Solution& sol, const Graph& graph) {
    // A simple heuristic for initial temperature: average weight / 10
    double avg_weight = 0;
    for (int i = 1; i <= graph.N; ++i) avg_weight += (double)graph.weights[i];
    return (avg_weight / graph.N) / 10.0;
}
