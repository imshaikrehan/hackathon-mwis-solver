# Development Guide: How the Solver Works

This document explains the architecture of the **MWIS-Solver** for anyone curious about how the pieces fit together.

## Architecture Overview

The solver is built modularly to separate concerns:

1.  **`Graph` class:** The backbone. It stores the adjacency list and handles structural questions (components, density, etc.).
2.  **`Solution` struct:** The "state" of our search. It maintains the current total score and a `blocked_count` array. The `blocked_count` is the secret sauce—it tells us in $O(1)$ if a vertex can be added without checking all its neighbors.
3.  **`GreedySolver`:** The quick-start engine. It gives us a valid starting point so we're never empty-handed.
4.  **`LocalSearch`:** The hill-climber. It takes a greedy solution and makes it better by looking at small swaps.
5.  **`AnnealingSolver`:** The explorer. It uses a cooling schedule to wander through the search space, occasionally taking "backward" steps to find higher peaks.
6.  **`Preprocessor`:** The pruner. It removes simple structures from the graph before the heavy lifting starts.

## Data Flow

```text
Input (N, M, weights, edges)
  |
  v
Graph Analysis (Components, Density)
  |
  v
Preprocessing (Isolated, Pendant)
  |
  v
Greedy Seeding (Deterministic + Randomized)
  |
  v
Local Search (Hill-Climb)
  |
  v
Simulated Annealing (Timed Loop)
  |
  v
Final Output
```

## Performance Tips

- Always use `-O3` flag for compilation.
- The `blocked_count` array must be kept in sync during all moves. This avoids expensive $O(M)$ scans.
- Fast I/O is crucial for large $N$.

---
*Happy Coding!*
