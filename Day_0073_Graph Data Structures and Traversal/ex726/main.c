#include "../graph.h"

int main(void) {
    Graph g={0}; add(&g,0,1,true); add(&g,0,2,true); add(&g,1,2,true); add(&g,2,3,true); add(&g,3,4,true);
    unsigned cases=0, critical=0;
    for(unsigned u=0;u<N;++u) for(unsigned v=u+1;v<N;++v) if(g.edge[u][v]) {
        Graph damaged=g; damaged.edge[u][v]=damaged.edge[v][u]=false;
        int d[N],p[N]; bool r[N][N]; bfs(&damaged,0,d,p); closure(&damaged,r);
        unsigned lost=0; for(unsigned j=0;j<N;++j) { assert((d[j]>=0)==r[0][j]); if(d[j]<0) ++lost; }
        if(lost) ++critical;
        printf("Link %u-%u removed: %u unreachable\n",u,v,lost); ++cases;
    }
    assert(cases==5 && critical==2); puts("5 single-link failures; 2 critical links: PASS");
}
