#include "common.h"

// BFS: first in, first out.
Result bfs(const Board& board, const Node& initial) {
    queue<Node> q;
    unordered_set<string> visited;
    Result r;
    auto start = chrono::steady_clock::now();
    q.push(initial);
    visited.insert(initial.state);

    while (!q.empty() && budget(r, start)) {
        Node current = q.front();
        q.pop();
        r.explored++;
        if (goal(board, current.state)) return solved(r, current);

        for (Node child : successors(board, current)) {
            r.generated++;
            if (visited.count(child.state) == 0) {
                visited.insert(child.state);
                q.push(child);
            }
        }
        r.peak = max(r.peak, (int)q.size());
    }
    return r;
}
