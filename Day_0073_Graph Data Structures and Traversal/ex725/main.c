#include "../graph.h"

int main(void) {
    for(unsigned mask=0;mask<1024;++mask) {
        Graph g={0}; unsigned bit=0;
        for(unsigned u=0;u<N;++u) for(unsigned v=u+1;v<N;++v) { if(mask&(1U<<bit)) add(&g,u,v,true); ++bit; }
        bool ref=false;
        for(unsigned colors=0;colors<(1U<<N);++colors) { bool ok=true;
            for(unsigned u=0;u<N;++u) for(unsigned v=u+1;v<N;++v) if(g.edge[u][v] && ((colors>>u)&1U)==((colors>>v)&1U)) ok=false;
            ref=ref||ok;
        }
        assert(bipartite(&g)==ref);
    }
    puts("1024 graphs checked against exhaustive color assignments: PASS");
}
