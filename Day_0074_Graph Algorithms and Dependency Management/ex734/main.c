#include "../graph.h"

typedef struct { unsigned u,v; int w; } Link;
static bool mst(Link *e,size_t n,int *cost) {
    for(size_t i=1;i<n;++i) { Link x=e[i]; size_t j=i; while(j && e[j-1].w>x.w) {e[j]=e[j-1]; --j;} e[j]=x; }
    unsigned p[N]={0,1,2,3,4},sz[N]={1,1,1,1,1},used=0; int sum=0;
    for(size_t i=0;i<n;++i) if(uf_union(p,sz,e[i].u,e[i].v)) {sum+=e[i].w; ++used;}
    if(used!=N-1) return false;
    *cost=sum; return true;
}
int main(void) {
    Link e[]={{0,1,4},{0,2,1},{1,2,2},{1,3,3},{2,3,5},{3,4,2}};
    int c=-1; assert(mst(e,sizeof e/sizeof e[0],&c) && c==8);
    assert(!mst(e,1,&c) && c==8); puts("MST cost=8; disconnected input preserves output: PASS");
}
