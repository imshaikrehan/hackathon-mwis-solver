#ifndef PREPROCESS_H
#define PREPROCESS_H

#include "graph.h"
#include "solution.h"

/**
 * Preprocessing rules to reduce graph size.
 */
class Preprocessor {
public:
    static void apply_rules(Graph& graph, Solution& forced_sol);

private:
    static bool remove_isolated(Graph& graph, Solution& forced_sol);
    static bool fold_pendant(Graph& graph, Solution& forced_sol);
    static bool apply_dominance(Graph& graph, Solution& forced_sol);
};

#endif // PREPROCESS_H
