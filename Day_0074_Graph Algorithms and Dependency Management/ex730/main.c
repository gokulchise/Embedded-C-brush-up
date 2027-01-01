#include "../graph.h"

int main(void) {
    for(unsigned mask=0;mask<512;++mask) {
        Weighted g=weighted(); for(unsigned u=0;u<3;++u) for(unsigned v=0;v<3;++v) if(mask&(1U<<(u*3+v))) weight(&g,u,v,(int)(u+v+1));
        int all[N][N]; floyd(&g,all);
        for(unsigned s=0;s<N;++s) { int d[N],p[N]; assert(dijkstra(&g,s,d,p)); for(unsigned v=0;v<N;++v) assert(all[s][v]==d[v]); }
    }
    puts("512 graphs; 12800 all-pairs distances: PASS");
}
