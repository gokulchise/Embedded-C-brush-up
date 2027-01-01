#include "../graph.h"

int main(void) {
    Weighted g=weighted(); weight(&g,0,1,4); weight(&g,0,2,1); weight(&g,2,1,2); weight(&g,1,3,1);
    int d[N],p[N]; unsigned out[N]; assert(dijkstra(&g,0,d,p));
    size_t n=path(p,0,3,out); assert(n==4 && out[0]==0 && out[1]==2 && out[2]==1 && out[3]==3);
    assert(path(p,0,4,out)==0); assert(path(p,0,0,out)==1);
    p[3]=1; p[1]=3; assert(path(p,0,3,out)==0);
    puts("Route 0 -> 2 -> 1 -> 3; unreachable and cycle rejected: PASS");
}
