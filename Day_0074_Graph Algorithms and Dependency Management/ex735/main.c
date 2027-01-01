#include "../graph.h"

static bool critical(const Graph *g,const unsigned duration[N],unsigned finish[N]) {
    unsigned o[N],start[N]={0}; if(!topo(g,o)) return false;
    for(unsigned i=0;i<N;++i) { unsigned u=o[i]; finish[u]=start[u]+duration[u];
        for(unsigned v=0;v<N;++v) if(g->edge[u][v] && finish[u]>start[v]) start[v]=finish[u]; }
    return true;
}
int main(void) {
    Graph g={0}; add(&g,0,2,false); add(&g,1,2,false); add(&g,2,3,false); add(&g,2,4,false);
    unsigned dur[N]={3,5,2,4,1},f[N]; assert(critical(&g,dur,f)); assert(f[2]==7 && f[3]==11 && f[4]==8);
    add(&g,3,0,false); assert(!critical(&g,dur,f)); puts("Critical completion=11 ticks; cycle rejected: PASS");
}
