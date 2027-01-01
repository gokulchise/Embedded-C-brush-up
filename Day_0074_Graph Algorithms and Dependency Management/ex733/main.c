#include "../graph.h"

int main(void) {
    unsigned p[N]={0,1,2,3,4},sz[N]={1,1,1,1,1};
    assert(uf_union(p,sz,0,1)); assert(uf_union(p,sz,2,3)); assert(uf_union(p,sz,1,3));
    assert(!uf_union(p,sz,0,2)); assert(uf_find(p,0)==uf_find(p,3)); assert(uf_find(p,0)!=uf_find(p,4));
    assert(sz[uf_find(p,0)]==4); puts("4 connected devices, one isolated; redundant union: PASS");
}
