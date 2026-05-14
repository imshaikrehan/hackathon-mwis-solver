#include "graph.h"
#include <queue>

Graph::Graph(int n, long long m) : N(n), M(m), adj(n + 1), degrees(n + 1, 0), weights(n + 1, 0) {}

void Graph::add_edge(int u, int v) {
    adj[u].push_back(v);
    adj[v].push_back(u);
    degrees[u]++;
    degrees[v]++;
}

void Graph::set_weights(const std::vector<long long>& w) {
    weights = w;
}

double Graph::get_density() const {
    if (N <= 1) return 0;
    return (2.0 * M) / (1.0 * N * (N - 1));
}

std::vector<int> Graph::get_sorted_vertices_by_score() const {
    std::vector<int> vertices(N);
    std::iota(vertices.begin(), vertices.end(), 1);
    
    std::sort(vertices.begin(), vertices.end(), [&](int a, int b) {
        double score_a = (double)weights[a] / (degrees[a] + 1);
        double score_b = (double)weights[b] / (degrees[b] + 1);
        return score_a > score_b;
    });
    
    return vertices;
}

std::vector<std::vector<int>> Graph::get_connected_components() const {
    std::vector<std::vector<int>> components;
    std::vector<bool> visited(N + 1, false);
    
    for (int i = 1; i <= N; ++i) {
        if (!visited[i]) {
            std::vector<int> component;
            std::queue<int> q;
            q.push(i);
            visited[i] = true;
            
            while (!q.empty()) {
                int u = q.front();
                q.pop();
                component.push_back(u);
                
                for (int v : adj[u]) {
                    if (!visited[v]) {
                        visited[v] = true;
                        q.push(v);
                    }
                }
            }
            components.push_back(component);
        }
    }
    return components;
}

bool Graph::is_bipartite(std::vector<int>& color) const {
    color.assign(N + 1, -1);
    for (int i = 1; i <= N; ++i) {
        if (color[i] == -1) {
            std::queue<int> q;
            q.push(i);
            color[i] = 0;
            while (!q.empty()) {
                int u = q.front();
                q.pop();
                for (int v : adj[u]) {
                    if (color[v] == -1) {
                        color[v] = 1 - color[u];
                        q.push(v);
                    } else if (color[v] == color[u]) {
                        return false;
                    }
                }
            }
        }
    }
    return true;
}
