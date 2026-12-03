#include "common.h"

// LIFO stack: follow a branch; limit depth to 60 moves.
Result dfs(const Board& b,const Node& initial) {
    stack<Node> st;
    unordered_map<string,int> depth;
    Result r;
    auto start=chrono::steady_clock::now();
    st.push(initial); depth[initial.state]=0;
    while(!st.empty() && budget(r,start)) {
        Node n=st.top(); st.pop();
        if((int)n.path.size()>depth[n.state]) continue;
        ++r.explored;
        if(goal(b,n.state)) return solved(r,n);
        if(n.path.size()>=60) { r.limited=true; continue; }
        for(Node c:successors(b,n)) {
            ++r.generated;
            int d=c.path.size();
            if(!depth.count(c.state)||d<depth[c.state]) {
                depth[c.state]=d; st.push(c);
            }
        }
        r.peak=max(r.peak,(int)st.size());
    }
    return r;
}
