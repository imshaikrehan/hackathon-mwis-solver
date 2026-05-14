#ifndef ANNEALING_H
#define ANNEALING_H

#include "graph.h"
#include "solution.h"
#include "utils.h"

/**
 * Simulated Annealing solver.
 * Uses probabilistic moves to explore the solution space.
 */
class AnnealingSolver {
public:
    static void solve(Solution& current_sol, const Graph& graph, const Timer& timer, double time_limit);

private:
    static double calculate_initial_temp(const Solution& sol, const Graph& graph);
};

#endif // ANNEALING_H
