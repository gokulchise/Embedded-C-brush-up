#include "../graph.h"

int main(void) {
    Weighted g=weighted(); weight(&g,0,1,4); weight(&g,0,2,1); weight(&g,2,1,2); weight(&g,1,3,1);
    int d[N],p[N]; assert(dijkstra(&g,0,d,p)); int expected[N]={0,3,1,4,INF};
    for(unsigned i=0;i<N;++i) assert(d[i]==expected[i]);
    weight(&g,3,4,-1); assert(!dijkstra(&g,0,d,p)); assert(d[3]==4);
    puts("Distances 0 3 1 4 INF; negative edge rejected: PASS");
}
