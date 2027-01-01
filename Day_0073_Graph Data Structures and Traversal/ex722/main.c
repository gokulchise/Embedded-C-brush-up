#include "../graph.h"

int main(void) {
    for(unsigned mask=0;mask<512;++mask) {
        Graph g={0}; for(unsigned u=0;u<3;++u) for(unsigned v=0;v<3;++v) g.edge[u][v]=(mask&(1U<<(u*3+v)))!=0;
        bool r[N][N]; closure(&g,r);
        for(unsigned s=0;s<N;++s) { int d[N],p[N]; bfs(&g,s,d,p); for(unsigned v=0;v<N;++v) assert(r[s][v]==(d[v]>=0)); }
    }
    puts("512 graphs; 12800 reachability entries: PASS");
}
