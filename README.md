# 15-Puzzle Solver: A* and Weighted A*

A C implementation of **A\*** and **Weighted A\*** (WA\*) for the 4×4 sliding puzzle, comparing priority queue implementations, heuristics and the effect of the weight `p`.

Practical assignment, TPRO 2CS, ESI (subject by Hidouci & Hadim).

## Contents

- [Features](#features)
- [Repository structure](#repository-structure)
- [Build and run](#build-and-run)
- [Algorithms](#algorithms)
- [Experimental results](#experimental-results)
- [Team](#team)

## Features

- Priority queue implemented as a **binary min-heap**, compared with a naive array.
- Three admissible heuristics: misplaced tiles, Manhattan distance, Manhattan with linear conflicts.
- **A\*** (`p = 1`) and **WA\*** (`p > 1`) in a single solver.
- Hash table of visited states, so a state is expanded again only if a shorter path reaches it.
- Automated experiments exported to CSV.

## Repository structure

```text
15-Puzzle-AStar-WAStar/
├── original/              # Source code provided with the assignment (unchanged)
├── src/
│   ├── node.h             # Search node structure
│   ├── min_heap.h/.c      # Binary min-heap
│   ├── astar_heap.c       # Original A* using the min-heap
│   ├── heuristics.h/.c    # Heuristic functions
│   ├── solver.h/.c        # A* / WA* solver with metrics
│   └── experiments.c      # Benchmark program
├── tests/
│   └── test_heap.c        # Min-heap test
├── results/
│   └── results.csv        # Benchmark output
└── README.md
```

## Build and run

**Requirement:** GCC. Run all commands from the project root. The commands below use Windows PowerShell.

### Benchmarks

```powershell
mkdir results -Force
gcc -O2 -Wall -Wextra -o experiments.exe src\experiments.c src\solver.c src\heuristics.c src\min_heap.c
.\experiments.exe
```

The results are written to `results/results.csv`.

> The full run takes several minutes, mostly because of the naive queue on large instances. For a quick run, set `LIMITE_NAIF` to `20000L` in `src/experiments.c` and rebuild.

### Single A* run

```powershell
gcc -O2 -Wall -Wextra -o astar_heap.exe src\astar_heap.c src\min_heap.c
.\astar_heap.exe
```

Prints the solution path for `init1` (cost: 18).

### Min-heap test

```powershell
gcc -Wall -Wextra -o test_heap.exe tests\test_heap.c src\min_heap.c
.\test_heap.exe
```

Expected output:

```text
Extraction order:
3 7 10 12 18
```

On Linux or macOS, use `/` in paths and `./` to run the programs.

## Algorithms

Nodes are ordered by `f(n) = g(n) + p × h(n)`, where `g` is the number of moves from the start and `h` the estimated number of moves to the goal.

| Heuristic | Description |
|---|---|
| Misplaced tiles | Number of tiles not in their goal position |
| Manhattan | Sum of the horizontal and vertical distances of each tile to its goal |
| Linear conflicts | Manhattan, plus 2 moves for each tile that must leave its goal row or column to let another pass |

With an admissible heuristic, A\* returns an optimal solution. WA\* gives up this guarantee, but its solution costs at most `p` times the optimal one.

| Priority queue | Insertion | Extraction of the minimum |
|---|---|---|
| Naive array | O(1) | O(n) |
| Binary min-heap | O(log n) | O(log n) |

## Experimental results

`C50`, `C60` and `C80` are configurations obtained with 50, 60 and 80 random moves from the goal. Times depend on the machine. Each run is limited to 2,000,000 expanded nodes.

### Min-heap vs naive queue (linear conflicts, p = 1)

| Instance | Cost | Heap (s) | Naive (s) |
|---|---|---|---|
| init2 | 31 | 0.005 | 0.021 |
| C80 | 38 | 0.013 | 0.249 |
| C50 | 42 | 0.368 | 83.042 |
| C60 | 42 | 0.540 | 150.716 |

The two queues break ties differently, so their numbers of expanded nodes are not identical.

### Heuristics: expanded nodes (heap, p = 1)

| Instance | Misplaced tiles | Manhattan | Linear conflicts |
|---|---|---|---|
| init1 | 1,511 | 177 | 77 |
| init2 | 1,129,962 | 2,200 | 1,916 |
| C80 | limit reached | 10,009 | 4,230 |
| C50 | limit reached | 296,218 | 99,889 |
| C60 | limit reached | 726,434 | 146,230 |

### Effect of the weight p (instance C60, Manhattan)

| p | Cost | Expanded nodes | Time (s) |
|---|---|---|---|
| 1.0 | 42 | 726,434 | 3.006 |
| 1.2 | 42 | 200,934 | 0.772 |
| 1.5 | 46 | 74,964 | 0.355 |
| 2.0 | 46 | 21,909 | 0.079 |
| 3.0 | 52 | 945 | 0.008 |
| 5.0 | 78 | 2,513 | < 0.001 |

### Conclusions

- The min-heap is essential when the frontier becomes large.
- More informed heuristics greatly reduce the number of expanded nodes.
- A larger `p` generally speeds up the search at the price of longer solutions, although not monotonically.

## Team

| Member | Contribution |
|---|---|
| Member 1 | Min-heap, integration into A\*, memory management, heap test |
| Member 2 | Heuristics, WA\*, visited-state table, experiments and analysis |