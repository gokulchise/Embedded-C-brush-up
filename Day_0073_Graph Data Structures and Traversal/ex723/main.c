#include "../graph.h"

int main(void) {
    Graph g={0}; add(&g,0,1,true); add(&g,1,2,true); assert(!undirected_cycle(&g));
    add(&g,2,0,true); assert(undirected_cycle(&g));
    g.edge[2][0]=g.edge[0][2]=false; assert(!undirected_cycle(&g));
    add(&g,4,4,true); assert(undirected_cycle(&g));
    puts("Tree, triangle, removed edge, self-loop: PASS");
}
