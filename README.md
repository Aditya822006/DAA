# Sokoban Lab

Interactive DAA course project: manual Sokoban, automatic solution replay, real C++ benchmarks, and a viva source viewer.

## Architecture
- public/: static HTML, CSS and browser JavaScript (UI and legal gameplay only).
- public/cpp/: exactly five .cpp files plus common.h. Four small independent solver functions and main.cpp for input/output.
- api/solve.js: validates a level and algorithm, invokes the compiled native C++ executable.
- Vercel compiles C++ at install time, packages engine/solver in the function, and serves the static UI.

## Local testing (Linux/macOS or WSL)
npm run build:cpp
npm test
npx vercel dev

Or run a single algorithm directly:
printf 'bfs 5 5\n#####\n# . #\n# $ #\n# @ #\n#####\n' | ./engine/solver

On Windows, use WSL or compile with a C++17 compiler. No database or API key required.

## Viva
BFS: FIFO queue. DFS: LIFO stack with best depth and 60-move cap. Greedy: min-heap ordered by h. A*: min-heap ordered by g+h, best g per state.
A state contains the player and box positions, with fixed walls/targets. All four search the same graph; cost is total moves, not pushes. Shared safe wall-corner pruning, 60,000 expansion limit and 1.8 second time limit. Exhaustion and resource limits are different. The nearest-target Manhattan sum is admissible and consistent (one push changes h by at most one). BFS and A* return shortest-move solutions if they find a goal. All runtime measurements are actual C++ execution time; no mock benchmarks.

Complexity: V is reachable states, E legal transitions. BFS O(V+E) graph operations; depth-aware DFS may revisit states; priority searches incur heap and heuristic costs. State/path copies add overhead. If F is walkable cells and B boxes, at most C(F,B)*(F-B) states are possible.

## Simplified C++ syntax
BFS and Greedy use explicit visited.count() and visited.insert(). DFS uses a depth map so shorter routes can be explored. Greedy stores h in each queued node; A* stores g, h and f. Named CompareH and CompareF structs replace lambda functions and decltype. The priority queue compares cached integer scores. No changes to the game rules, limits, or API.

See [VIVA.md](VIVA.md) for quick code modification exercises.
