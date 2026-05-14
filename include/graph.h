#ifndef GRAPH_H
#define GRAPH_H

#include <vector>
#include <numeric>
#include <algorithm>

/**
 * Graph class to store the conflict network.
 * Includes methods for structural analysis.
 */
class Graph {
public:
    int N;
    long long M;
    std::vector<std::vector<int>> adj;
    std::vector<int> degrees;
    std::vector<long long> weights;

    Graph(int n, long long m);
    void add_edge(int u, int v);
    void set_weights(const std::vector<long long>& w);

    double get_density() const;
    std::vector<int> get_sorted_vertices_by_score() const;
    std::vector<std::vector<int>> get_connected_components() const;
    
    bool is_bipartite(std::vector<int>& color) const;
};

#endif // GRAPH_H
