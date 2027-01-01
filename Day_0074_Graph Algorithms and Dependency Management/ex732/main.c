#include "../graph.h"

static bool dag(const Weighted *w,unsigned s,int d[N]) {
    if(s>=N) return false;
    Graph g={0}; for(unsigned u=0;u<N;++u) for(unsigned v=0;v<N;++v) g.edge[u][v]=w->w[u][v]!=INF;
    unsigned o[N]; if(!topo(&g,o)) return false;
    for(unsigned i=0;i<N;++i) d[i]=INF;
    d[s]=0;
    for(unsigned i=0;i<N;++i) { unsigned u=o[i]; if(d[u]==INF) continue;
        for(unsigned v=0;v<N;++v) if(g.edge[u][v] && d[u]+w->w[u][v]<d[v]) d[v]=d[u]+w->w[u][v]; }
    return true;
}
int main(void) {
    Weighted w=weighted(); weight(&w,0,1,4); weight(&w,0,2,2); weight(&w,1,3,-5); weight(&w,2,3,1);
    int d[N],ref[N]; assert(dag(&w,0,d) && bellman(&w,0,ref)); for(unsigned i=0;i<N;++i) assert(d[i]==ref[i]);
    assert(d[3]==-1); weight(&w,3,0,1); assert(!dag(&w,0,d)); puts("DAG cost -1; cyclic input rejected: PASS");
}
