#ifndef LOCAL_SEARCH_H
#define LOCAL_SEARCH_H

#include "graph.h"
#include "solution.h"

/**
 * Local search to improve a solution via swaps.
 */
class LocalSearch {
public:
    static bool apply_1_1_swaps(Solution& sol, const Graph& graph);
    static bool apply_1_2_swaps(Solution& sol, const Graph& graph);
    static void hill_climb(Solution& sol, const Graph& graph);
};

#endif // LOCAL_SEARCH_H
