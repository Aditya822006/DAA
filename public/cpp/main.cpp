#include "common.h"

// Read a rectangular puzzle; call the selected algorithm; emit JSON.
int main() {
    string algo,row;
    Board b;
    if(!(cin>>algo>>b.w>>b.h)||b.w<1||b.h<1||b.w>20||b.h>20) return 1;
    getline(cin,row);
    Node initial;
    int players=0,boxes=0;
    for(int y=0;y<b.h;++y) {
        getline(cin,row);
        if((int)row.size()!=b.w) return 1;
        for(char c:row) {
            int p=b.tiles.size();
            bool t=c=='.'||c=='*'||c=='+';
            bool box=c=='$'||c=='*',player=c=='@'||c=='+';
            b.tiles+=c=='#'?'#':t?'.':' ';
            initial.state+=box?'B':player?'P':' ';
            if(t) b.targets.push_back(p);
            players+=player; boxes+=box;
        }
    }
    if(players!=1||boxes<1||boxes!=(int)b.targets.size()) return 1;
    auto start=chrono::steady_clock::now();
    Result r;
    if(algo=="bfs") r=bfs(b,initial);
    else if(algo=="dfs") r=dfs(b,initial);
    else if(algo=="greedy") r=greedy(b,initial);
    else if(algo=="astar") r=astar(b,initial);
    else return 1;
    double ms=chrono::duration<double,milli>(chrono::steady_clock::now()-start).count();
    cout<<"{\"solved\":"<<(r.solved?"true":"false")
        <<",\"limited\":"<<(!r.solved&&r.limited?"true":"false")
        <<",\"path\":\""<<r.path<<"\",\"pushes\":"<<r.pushes
        <<",\"explored\":"<<r.explored<<",\"generated\":"<<r.generated
        <<",\"peak\":"<<r.peak<<",\"ms\":"<<ms<<"}\n";
}
