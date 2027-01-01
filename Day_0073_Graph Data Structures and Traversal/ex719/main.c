#include "../graph.h"

int main(void) {
    Graph g={0}; add(&g,0,1,true); add(&g,0,2,true); add(&g,1,3,true); add(&g,2,3,true);
    int d[N],p[N]; bfs(&g,0,d,p); int expected[N]={0,1,1,2,-1};
    for(unsigned i=0;i<N;++i) assert(d[i]==expected[i]);
    assert(p[3]==1); bfs(&g,N,d,p); for(unsigned i=0;i<N;++i) assert(d[i]==-1);
    puts("Hop distances 0 1 1 2 -1; invalid source: PASS");
}
