#ifndef SOLUTION_H
#define SOLUTION_H

#include <vector>
#include <cstdint>

/**
 * Represents a candidate solution for the MWIS problem.
 * Tracks selected vertices and conflict counts efficiently.
 */
struct Solution {
    int N;
    std::vector<bool> selected;
    std::vector<int> blocked_count; // Number of selected neighbors for each vertex
    long long total_score;

    Solution(int n);

    void add_vertex(int v, const std::vector<std::vector<int>>& adj, const std::vector<long long>& weights);
    void remove_vertex(int v, const std::vector<std::vector<int>>& adj, const std::vector<long long>& weights);
    
    // Check if a vertex can be added without conflict
    bool is_addable(int v) const {
        return !selected[v] && blocked_count[v] == 0;
    }

    bool is_valid(const std::vector<std::vector<int>>& adj) const;
};

#endif // SOLUTION_H
