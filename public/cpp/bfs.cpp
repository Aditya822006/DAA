#include "common.h"

// FIFO queue: first solution has minimum moves.
Result bfs(const Board& b,const Node& initial) {
    queue<Node> q;
    unordered_set<string> visited;
    Result r;
    auto start=chrono::steady_clock::now();
    q.push(initial); visited.insert(initial.state);
    while(!q.empty() && budget(r,start)) {
        Node n=q.front(); q.pop();
        ++r.explored;
        if(goal(b,n.state)) return solved(r,n);
        for(Node c:successors(b,n)) {
            ++r.generated;
            if(visited.insert(c.state).second) q.push(c);
        }
        r.peak=max(r.peak,(int)q.size());
    }
    return r;
}
