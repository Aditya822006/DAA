#include "common.h"

// Smallest h gets highest priority.
struct CompareH {
    bool operator()(const Node& a, const Node& b) const {
        return a.h > b.h;
    }
};

Result greedy(const Board& board, const Node& initial) {
    priority_queue<Node, vector<Node>, CompareH> q;
    unordered_set<string> visited;
    Result r;
    auto start = chrono::steady_clock::now();

    Node first = initial;
    first.h = heuristic(board, first.state);
    q.push(first);
    visited.insert(first.state);

    while (!q.empty() && budget(r, start)) {
        Node current = q.top();
        q.pop();
        r.explored++;
        if (goal(board, current.state)) return solved(r, current);

        for (Node child : successors(board, current)) {
            r.generated++;
            if (visited.count(child.state) == 0) {
                visited.insert(child.state);
                child.h = heuristic(board, child.state);
                q.push(child);
            }
        }
        r.peak = max(r.peak, (int)q.size());
    }
    return r;
}
