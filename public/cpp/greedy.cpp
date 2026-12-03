#include "common.h"

// Priority queue: smallest estimated remaining cost h(n).
Result greedy(const Board& b,const Node& initial) {
    auto cmp=[&](const Node& a,const Node& c) {
        return heuristic(b,a.state)>heuristic(b,c.state);
    };
    priority_queue<Node,vector<Node>,decltype(cmp)> q(cmp);
    unordered_set<string> visited;
    Result r;
    auto start=chrono::steady_clock::now();
    q.push(initial); visited.insert(initial.state);
    while(!q.empty() && budget(r,start)) {
        Node n=q.top(); q.pop();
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
