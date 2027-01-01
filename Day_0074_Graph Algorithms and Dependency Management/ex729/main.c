#include "../graph.h"

int main(void) {
    Weighted g=weighted(); weight(&g,0,1,4); weight(&g,0,2,5); weight(&g,1,2,-3);
    int d[N]; assert(bellman(&g,0,d)); assert(d[2]==1 && d[4]==INF);
    weight(&g,3,4,-1); weight(&g,4,3,-1); assert(bellman(&g,0,d));
    weight(&g,2,1,1); assert(!bellman(&g,0,d));
    puts("Negative edge, unreachable cycle, reachable negative cycle: PASS");
}
