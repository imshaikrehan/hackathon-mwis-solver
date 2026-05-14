# The Mathematics of Maximum Weight Independent Set

Solving MWIS isn't just about coding; it's about understanding the underlying structure of conflicts and optimization.

## 1. Complexity
The Independent Set problem is one of **Karp's 21 NP-complete problems**. This means there is no known polynomial-time algorithm to solve it exactly for all graphs. For a graph with $N$ vertices, a brute-force approach would take $O(2^N)$ time—which is impossible for $N=200,000$!

## 2. Duality
The Maximum Independent Set of a graph $G$ is exactly the **Maximum Clique** of the complement graph $\bar{G}$.
$$ \alpha(G) = \omega(\bar{G}) $$

## 3. The Boltzmann Distribution
In our Simulated Annealing solver, we use the acceptance probability:
$$ P(\text{accept}) = \exp\left(\frac{\Delta S}{T}\right) $$
This is directly inspired by statistical mechanics! In nature, as a system cools, it seeks its ground state (minimum energy). By mapping "Energy" to "-Score", we use this physical process to find our maximum score.

## 4. Random Graph Theory
In a random graph $G(n, p)$ (where each edge exists with probability $p$), the size of the maximum independent set is roughly:
$$ \alpha(G) \approx \frac{2 \log n}{\log(1/1-p)} $$
For $p=0.5$, this is $2 \log_2 n$.

## Fun Fact
> The "Independent Set" problem is also known as the "Stable Set" problem. It's stable because no two elements are "reactive" (conflicting) with each other!

---
*Keep exploring the graph!*
