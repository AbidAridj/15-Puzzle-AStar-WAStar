# 15-Puzzle Solver — A* and Weighted A*

## Project Overview

This project implements search algorithms to solve the **15-Puzzle**, a sliding puzzle played on a 4×4 grid. The objective is to reach the goal configuration by moving the empty cell (`0`) and rearranging the numbered tiles.

The project focuses on implementing and comparing:

- **A\*** search.
- **Weighted A\*** search.
- Heuristic evaluation.
- Priority queue implementations and search performance.

The original source code provided for the practical assignment is preserved in the `original/` directory. All development and modifications are made in `src/`.

## Repository Structure

```text
15-Puzzle-AStar-WAStar/
│
├── original/
│   ├── taquin15_original.c
│   └── taquin15_example.txt
│
├── src/
│   ├── astar_heap.c
│   ├── min_heap.c
│   ├── min_heap.h
│   └── node.h
│
├── tests/
│   └── test_heap.c
│
├── results/
├── docs/
├── .gitignore
└── README.md
```

## Requirements

- GCC compiler
- Windows PowerShell or another terminal
- Git (optional, for version control)

## Compilation and Execution

Run the following commands from the project root directory.

### 1. Test the Min-Heap

Compile the heap test:

```powershell
gcc -Wall -Wextra -o tests\test_heap.exe tests\test_heap.c src\min_heap.c
```

Run it:

```powershell
.\tests\test_heap.exe
```

Expected output:

```text
Extraction order:
3 7 10 12 18
```

This test verifies that elements are extracted in ascending order of their priority (`cout`).

### 2. Run A* with the Min-Heap

Compile the solver:

```powershell
gcc -Wall -Wextra -g -o src\astar_heap.exe src\astar_heap.c src\min_heap.c
```

Run the program:

```powershell
.\src\astar_heap.exe
```

The program displays the solution path and its total cost.

For the current test configuration, the solution cost is:

```text
Cout = 18
```

## Min-Heap Implementation

The priority queue used by the modified A* implementation is a **binary min-heap**.

Each node is ordered according to its `cout` value. The node with the smallest priority is always located at the root of the heap.

The implementation provides the following operations:

| Operation | Description | Complexity |
|---|---|---|
| `heap_init` | Initializes the heap | O(1) |
| `heap_insert` | Inserts a node and restores heap order | O(log n) |
| `heap_extract_min` | Removes and returns the node with minimum priority | O(log n) |
| `heap_is_empty` | Checks whether the heap is empty | O(1) |
| `heap_free` | Releases the heap's internal array | O(1) |

The heap uses dynamic resizing: its capacity doubles when it becomes full.

### Node Representation

The shared node structure is defined in `src/node.h`.

Each search node contains:

- `m`: the puzzle configuration.
- `g`: the cost from the initial state.
- `h`: the heuristic value.
- `cout`: the priority used by the search.
- `pere`: a pointer to the parent node, used to reconstruct the solution path.

### Memory Management

The A* implementation uses a `NodePool` to keep track of allocated search nodes.

This allows the program to release all allocated nodes after the search and solution display are completed, including nodes that were not selected for expansion.

## Current Implementation Status

| Component | Status |
|---|---|
| Original source preservation | Completed |
| Binary Min-Heap | Implemented and tested |
| A* integration with Min-Heap | Implemented |
| Node memory management | Implemented |
| Manhattan heuristic | To be completed / verified |
| Weighted A* | To be completed / verified |
| Algorithm comparison and performance evaluation | To be completed |

## Notes

- Do not modify the professor's original source file in `original/`.
- Implementations and experiments should be kept in `src/`.
- Heap-specific tests should be placed in `tests/`.
- Performance results should be recorded in `results/`.
- Update this README as the remaining components are implemented and tested.

## Team Project

This repository is developed as part of a practical assignment on heuristic search algorithms for the 15-Puzzle problem.