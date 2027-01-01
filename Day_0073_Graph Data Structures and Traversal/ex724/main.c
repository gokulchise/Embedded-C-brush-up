#include "../graph.h"

int main(void) {
    for(unsigned mask=0;mask<512;++mask) {
        Graph g={0}; for(unsigned u=0;u<3;++u) for(unsigned v=0;v<3;++v) g.edge[u][v]=(mask&(1U<<(u*3+v)))!=0;
        unsigned order[N]; assert(directed_cycle(&g)==!topo(&g,order));
    }
    puts("512 directed graphs; DFS vs Kahn oracle: PASS");
}
