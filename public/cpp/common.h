#pragma once
#include <algorithm>
#include <chrono>
#include <cstdlib>
#include <iostream>
#include <queue>
#include <stack>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>
using namespace std;
struct Board { int w,h; string tiles; vector<int> targets; };
struct Node { string state,path; int pushes=0; };
struct Result {
    bool solved=false, limited=false;
    string path;
    int pushes=0, explored=0, generated=0, peak=1;
};
inline const string directions="UDLR";
inline int neighbor(const Board& b,int p,char d) {
    int x=p%b.w,y=p/b.w;
    if(d=='U') --y; if(d=='D') ++y;
    if(d=='L') --x; if(d=='R') ++x;
    if(x<0||y<0||x>=b.w||y>=b.h) return -1;
    int q=y*b.w+x;
    return b.tiles[q]=='#'?-1:q;
}
inline bool goal(const Board& b,const string& s) {
    for(int t:b.targets) if(s[t]!='B') return false;
    return true;
}
// Shared legal-move generator. Reject permanent non-target wall corners.
inline vector<Node> successors(const Board& b,const Node& n) {
    vector<Node> out;
    int p=n.state.find('P');
    for(char d:directions) {
        int q=neighbor(b,p,d);
        if(q<0) continue;
        Node c=n;
        if(n.state[q]=='B') {
            int r=neighbor(b,q,d);
            if(r<0||n.state[r]=='B') continue;
            if(b.tiles[r]!='.' &&
               (neighbor(b,r,'U')<0||neighbor(b,r,'D')<0) &&
               (neighbor(b,r,'L')<0||neighbor(b,r,'R')<0)) continue;
            c.state[r]='B'; ++c.pushes;
        }
        c.state[p]=' '; c.state[q]='P'; c.path+=d;
        out.push_back(c);
    }
    return out;
}
// Admissible and consistent: sum of nearest-target Manhattan distances.
inline int heuristic(const Board& b,const string& s) {
    int h=0;
    for(int p=0;p<(int)s.size();++p) if(s[p]=='B') {
        int best=100000;
        for(int t:b.targets)
            best=min(best,abs(p/b.w-t/b.w)+abs(p%b.w-t%b.w));
        h+=best;
    }
    return h;
}
inline bool budget(Result& r,chrono::steady_clock::time_point start) {
    if(r.explored>=60000 ||
       chrono::steady_clock::now()-start>chrono::milliseconds(1800)) {
        r.limited=true; return false;
    }
    return true;
}
inline Result solved(Result r,const Node& n) {
    r.solved=true; r.path=n.path; r.pushes=n.pushes; return r;
}
Result bfs(const Board&,const Node&);
Result dfs(const Board&,const Node&);
Result greedy(const Board&,const Node&);
Result astar(const Board&,const Node&);
