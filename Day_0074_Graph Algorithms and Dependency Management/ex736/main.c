#include "../graph.h"

typedef struct { bool on[N]; unsigned started[N],stopped[N]; size_t ns,nt; } System;
static bool startup(const Graph *g,System *s,int fail) {
    unsigned order[N]; if(!topo(g,order)) return false;
    for(unsigned i=0;i<N;++i) {
        unsigned u=order[i];
        for(unsigned v=0;v<N;++v) if(g->edge[v][u]) assert(s->on[v]);
        if((int)u==fail) {
            for(size_t k=s->ns;k>0;--k) { unsigned v=s->started[k-1]; s->on[v]=false; s->stopped[s->nt++]=v; }
            return false;
        }
        s->on[u]=true; s->started[s->ns++]=u;
    }
    return true;
}
int main(void) {
    Graph g={0}; add(&g,0,1,false); add(&g,0,2,false); add(&g,1,3,false); add(&g,2,3,false); add(&g,3,4,false);
    for(int fail=-1;fail<N;++fail) {
        System s={0}; bool ok=startup(&g,&s,fail); assert(ok==(fail<0));
        if(ok) {assert(s.ns==N); for(unsigned i=0;i<N;++i) assert(s.on[i]);}
        else {assert(s.ns==s.nt); for(unsigned i=0;i<N;++i) assert(!s.on[i]); for(size_t i=0;i<s.ns;++i) assert(s.stopped[i]==s.started[s.ns-1-i]);}
    }
    add(&g,4,0,false); System s={0}; assert(!startup(&g,&s,-1) && s.ns==0);
    puts("Successful startup, 5 injected failures, reverse cleanup, cycle rejection: PASS");
}
