#include "../graph.h"

int main(void) {
    for(unsigned mask=0;mask<512;++mask) {
        Graph g={0}; for(unsigned u=0;u<3;++u) for(unsigned v=0;v<3;++v) g.edge[u][v]=(mask&(1U<<(u*3+v)))!=0;
        for(unsigned s=0;s<3;++s) { bool seen[N]={false}; int d[N],p[N]; dfs_visit(&g,s,seen); bfs(&g,s,d,p);
            for(unsigned v=0;v<N;++v) assert(seen[v]==(d[v]>=0)); }
    }
    puts("1536 DFS/BFS reachability comparisons: PASS");
}
