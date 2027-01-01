#include "../graph.h"

enum { EC=6 }; typedef struct { unsigned v; int next; } Edge;
typedef struct { int head[N]; Edge a[EC]; unsigned n; } List;
static bool insert(List *g,unsigned u,unsigned v) {
    if(u>=N || v>=N || g->n==EC) return false;
    for(int i=g->head[u];i>=0;i=g->a[i].next) if(g->a[i].v==v) return false;
    unsigned i=g->n++; g->a[i]=(Edge){v,g->head[u]}; g->head[u]=(int)i; return true;
}
int main(void) {
    List g={0}; for(unsigned i=0;i<N;++i) g.head[i]=-1;
    assert(insert(&g,0,1)); assert(!insert(&g,0,1));
    for(unsigned v=2;v<N;++v) assert(insert(&g,0,v));
    assert(insert(&g,1,2)); assert(insert(&g,2,3)); assert(!insert(&g,3,4));
    unsigned count=0; for(int i=g.head[0];i>=0;i=g.a[i].next) ++count;
    assert(count==4 && g.n==EC); puts("6 edges; duplicate and pool exhaustion: PASS");
}
