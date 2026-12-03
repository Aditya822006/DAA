#include "common.h"

// Smallest f gets highest priority.
struct CompareF {
    bool operator()(const Node& a, const Node& b) const {
        return a.f > b.f;
    }
};

Result astar(const Board& board, const Node& initial) {
    priority_queue<Node, vector<Node>, CompareF> q;
    unordered_map<string, int> best;
    Result r;
    auto start = chrono::steady_clock::now();

    Node first = initial;
    first.g = 0;
    first.h = heuristic(board, first.state);
    first.f = first.g + first.h;
    q.push(first);
    best[first.state] = 0;

    while (!q.empty() && budget(r, start)) {
        Node current = q.top();
        q.pop();
        if (current.g > best[current.state]) continue;
        r.explored++;
        if (goal(board, current.state)) return solved(r, current);

        for (Node child : successors(board, current)) {
            r.generated++;
            child.g = current.g + 1;
            if (best.count(child.state) == 0 ||
                child.g < best[child.state]) {
                best[child.state] = child.g;
                child.h = heuristic(board, child.state);
                child.f = child.g + child.h;
                q.push(child);
            }
        }
        r.peak = max(r.peak, (int)q.size());
    }
    return r;
}
