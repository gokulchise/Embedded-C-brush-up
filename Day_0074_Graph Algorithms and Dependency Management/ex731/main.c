#include "../graph.h"

int main(void) {
    Graph g={0}; add(&g,0,2,false); add(&g,1,2,false); add(&g,2,3,false); add(&g,3,4,false);
    unsigned order[N],pos[N]; assert(topo(&g,order));
    for(unsigned i=0;i<N;++i) pos[order[i]]=i;
    for(unsigned u=0;u<N;++u) for(unsigned v=0;v<N;++v) if(g.edge[u][v]) assert(pos[u]<pos[v]);
    add(&g,4,0,false); assert(!topo(&g,order)); puts("Dependency ordering and cycle rejection: PASS");
}
