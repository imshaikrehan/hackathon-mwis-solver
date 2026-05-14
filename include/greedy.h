#ifndef GREEDY_H
#define GREEDY_H

#include "graph.h"
#include "solution.h"

/**
 * Greedy solver to find initial valid solutions.
 */
class GreedySolver {
public:
    static Solution solve(const Graph& graph);
    static Solution solve_randomized(const Graph& graph, double noise = 0.1);
};

#endif // GREEDY_H
