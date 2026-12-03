#include "common.h"

// Priority queue: smallest f(n) = g(n) + h(n).
Result astar(const Board& b,const Node& initial) {
    auto cmp=[&](const Node& a,const Node& c) {
        return a.path.size()+heuristic(b,a.state)>
               c.path.size()+heuristic(b,c.state);
    };
    priority_queue<Node,vector<Node>,decltype(cmp)> q(cmp);
    unordered_map<string,int> best;
    Result r;
    auto start=chrono::steady_clock::now();
    q.push(initial); best[initial.state]=0;
    while(!q.empty() && budget(r,start)) {
        Node n=q.top(); q.pop();
        if((int)n.path.size()>best[n.state]) continue;
        ++r.explored;
        if(goal(b,n.state)) return solved(r,n);
        for(Node c:successors(b,n)) {
            ++r.generated;
            int g=c.path.size();
            if(!best.count(c.state)||g<best[c.state]) {
                best[c.state]=g; q.push(c);
            }
        }
        r.peak=max(r.peak,(int)q.size());
    }
    return r;
}
