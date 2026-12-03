# Quick viva guide — simplified solvers

All four algorithms use the same state (player plus box positions), goal test, and legal moves. Every move costs one. Search limits: 60,000 states and 1.8 seconds; DFS also stops expanding at depth 60. Counters only measure performance.

| Algorithm | Container | Next node | Duplicate handling |
|---|---|---|---|
| BFS | queue | front | visited set |
| DFS | stack | top | shortest discovered depth |
| Greedy | priority_queue | smallest h | visited set |
| A* | priority_queue | smallest f = g+h | best actual cost g |

## A* — three important lines
```cpp
child.g = current.g + 1;
child.h = heuristic(board, child.state);
child.f = child.g + child.h;
``

The priority queue uses CompareF, whose comparison is `return a.f > b.f;`. The greater-than operator creates min-priority behavior. The map `best` prevents expansion of more expensive paths to the same state.

## Live modifications to try (then revert)

- Change BOTH initial and child f calculations to f = g: uniform-cost search, equivalent shortest-move cost to BFS.
- Change BOTH initial and child f calculations to f = h: Greedy priority; the best-g map still differs from the dedicated Greedy solver.
- Change BOTH f calculations to f = g + 2*h: weighted A*, may sacrifice optimality.
- Reverse CompareF from > to <: selects the largest f instead, losing A* optimality.
- Rename a variable everywhere it is used: no behavior change.
- Change DFS depth limit from 60 to 30: more restrictive search, may miss solutions.
- Change directions in common.h: changes tie/exploration order, not the legal move set, if all four directions are retained.

## Manhattan distance
`abs(row1-row2) + abs(col1-col2)`. For each box, take its nearest target distance and sum. It ignores obstacles and extra player movement, so it is an admissible lower bound. It is consistent because a legal move changes the heuristic by at most one.

## Verification
Run `npm run build:cpp` and `npm test` using Linux/macOS or WSL. The tests validate every reported path and check BFS/A* solution length equality when both finish. Some bounded searches can reach the limit.
