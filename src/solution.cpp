#include "solution.h"
#include <iostream>

Solution::Solution(int n) : N(n), selected(n + 1, false), blocked_count(n + 1, 0), total_score(0) {}

void Solution::add_vertex(int v, const std::vector<std::vector<int>>& adj, const std::vector<long long>& weights) {
    if (selected[v]) return;
    selected[v] = true;
    total_score += weights[v];
    for (int neighbor : adj[v]) {
        blocked_count[neighbor]++;
    }
}

void Solution::remove_vertex(int v, const std::vector<std::vector<int>>& adj, const std::vector<long long>& weights) {
    if (!selected[v]) return;
    selected[v] = false;
    total_score -= weights[v];
    for (int neighbor : adj[v]) {
        blocked_count[neighbor]--;
    }
}

bool Solution::is_valid(const std::vector<std::vector<int>>& adj) const {
    for (int i = 1; i <= N; ++i) {
        if (selected[i]) {
            for (int neighbor : adj[i]) {
                if (selected[neighbor]) return false;
            }
        }
    }
    return true;
}
