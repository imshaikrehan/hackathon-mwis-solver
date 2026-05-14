# MWIS-Solver: The Ultimate Hackathon Squad Assembler

Welcome to the **MWIS-Solver**! This project is dedicated to solving the Maximum Weight Independent Set (MWIS) problem, specifically tailored for assembling the best possible hackathon team under the constraints of departmental drama and rivalries.

## The Mission

Given a pool of $N$ talented freshman coders, each with a specific "Skill Rating," we want to pick a subset of coders such that:
1. No two coders in the team have a conflict (rivalry).
2. The total sum of skill ratings is maximized.

This is a classic NP-hard problem, but we don't let complexity stop us. We use a combination of graph theory, exact reductions, and meta-heuristics to find high-quality solutions even for massive pools (up to 200,000 coders!).

## Features

- **Exact Reductions:** We prune the graph using rules like isolated vertex removal, pendant vertex folding, and dominance checks.
- **Structural Analysis:** We detect if the conflict graph is a tree or bipartite, allowing us to find the *optimal* solution in polynomial time.
- **Heuristic Seeds:** Multiple greedy strategies to get a solid baseline.
- **Local Search:** (1,1) and (1,2) swaps to climb the hill of skill ratings.
- **Simulated Annealing:** A physics-inspired approach to escape local optima and find the global peaks.

## Fun Fact

> Did you know? The Independent Set problem is equivalent to the Clique problem on the complement graph. It's also one of Karp's 21 NP-complete problems! 
> 
> Also, in a random graph with $N$ vertices where each edge exists with probability $1/2$, the size of the maximum independent set is approximately $2 \log_2 N$. Math is everywhere!

## How to Build

```bash
g++ -O3 main.cpp graph.cpp preprocess.cpp greedy.cpp local_search.cpp annealing.cpp solution.cpp -o mwis_solver
```

## Usage

```bash
./mwis_solver < input.txt
```

## Mission Accomplished

The **MWIS-Solver** is ready for action. It's been a journey through graph theory, optimization, and C++ performance tuning. We've built a robust tool that can handle massive coder pools and find the ultimate hackathon squad.

---
*Made with <3 and a bit of Graph Theory.*
