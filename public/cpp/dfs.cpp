#include "common.h"

// DFS: last in, first out. Limit the search to 60 moves.
Result dfs(const Board& board, const Node& initial) {
    stack<Node> st;
    unordered_map<string, int> depth;
    Result r;
    auto start = chrono::steady_clock::now();
    st.push(initial);
    depth[initial.state] = 0;

    while (!st.empty() && budget(r, start)) {
        Node current = st.top();
        st.pop();
        int d = current.path.size();
        if (d > depth[current.state]) continue;
        r.explored++;
        if (goal(board, current.state)) return solved(r, current);
        if (d >= 60) {
            r.limited = true;
            continue;
        }

        for (Node child : successors(board, current)) {
            r.generated++;
            int nextDepth = child.path.size();
            if (depth.count(child.state) == 0 ||
                nextDepth < depth[child.state]) {
                depth[child.state] = nextDepth;
                st.push(child);
            }
        }
        r.peak = max(r.peak, (int)st.size());
    }
    return r;
}
