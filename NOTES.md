# Implementation Notes

A few things I learned while building this solver:

- **Graph Density matters:** For sparse graphs, the Greedy approach is surprisingly strong. For dense graphs, Simulated Annealing is the only way to make progress.
- **The Power of (1,2) swaps:** While (1,1) swaps are fast, (1,2) swaps are where the real gains are made in later stages of the search.
- **Floating Point Math:** Using `double` for the temperature and probabilities in SA is necessary, but we should be careful with `std::exp` as it can be slow if called millions of times. Pre-calculating some values might be a future optimization.
- **Memory Management:** With $N=200,000$, we need to be careful with memory. The adjacency list is the biggest consumer. Using `std::vector<int>` for neighbors is efficient enough for this scale.

## Future Improvements

- Implement **Clique Cover** upper bound for early termination.
- Add **(2,3) swaps** or more complex kernels.
- Parallelize the Simulated Annealing (running multiple chains in parallel).

---
*Onward to the next challenge!*
