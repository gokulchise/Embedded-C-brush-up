#include "../graph.h"

int main(void) {
    Graph g={0};
    assert(add(&g,0,1,false)); assert(g.edge[0][1] && !g.edge[1][0]);
    assert(add(&g,2,3,true)); assert(g.edge[2][3] && g.edge[3][2]);
    assert(!add(&g,N,0,true)); assert(!add(&g,0,N,false));
    unsigned count=0; for(unsigned i=0;i<N;++i) for(unsigned j=0;j<N;++j) if(g.edge[i][j]) ++count;
    assert(count==3); puts("3 directed entries; invalid endpoints rejected: PASS");
}
