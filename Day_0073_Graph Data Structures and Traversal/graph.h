#ifndef GRAPH_H
#define GRAPH_H
#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

enum { N=5, INF=1000000 };
typedef struct { bool edge[N][N]; } Graph;
typedef struct { int w[N][N]; } Weighted;
static inline bool add(Graph *g, unsigned u, unsigned v, bool undirected) {
    if (u>=N || v>=N) return false;
    g->edge[u][v]=true;
    if (undirected) g->edge[v][u]=true;
    return true;
}
static inline void bfs(const Graph *g, unsigned s, int d[N], int parent[N]) {
    unsigned q[N], head=0, tail=0;
    for (unsigned i=0;i<N;++i) { d[i]=-1; parent[i]=-1; }
    if (s>=N) return;
    d[s]=0; q[tail++]=s;
    while(head<tail) {
        unsigned u=q[head++];
        for(unsigned v=0;v<N;++v) if(g->edge[u][v] && d[v]<0) {
            d[v]=d[u]+1; parent[v]=(int)u; q[tail++]=v;
        }
    }
}
static inline void dfs_visit(const Graph *g, unsigned u, bool seen[N]) {
    seen[u]=true;
    for(unsigned v=0;v<N;++v) if(g->edge[u][v] && !seen[v]) dfs_visit(g,v,seen);
}
static inline unsigned components(const Graph *g) {
    bool seen[N]={false}; unsigned count=0;
    for(unsigned u=0;u<N;++u) if(!seen[u]) { ++count; dfs_visit(g,u,seen); }
    return count;
}
static inline void closure(const Graph *g, bool r[N][N]) {
    for(unsigned i=0;i<N;++i) for(unsigned j=0;j<N;++j) r[i][j]=i==j || g->edge[i][j];
    for(unsigned k=0;k<N;++k) for(unsigned i=0;i<N;++i) for(unsigned j=0;j<N;++j)
        r[i][j]=r[i][j] || (r[i][k] && r[k][j]);
}
static inline bool undirected_visit(const Graph *g,unsigned u,int parent,bool seen[N]) {
    seen[u]=true;
    for(unsigned v=0;v<N;++v) if(g->edge[u][v]) {
        if(!seen[v]) { if(undirected_visit(g,v,(int)u,seen)) return true; }
        else if((int)v!=parent) return true;
    }
    return false;
}
static inline bool undirected_cycle(const Graph *g) {
    bool seen[N]={false};
    for(unsigned u=0;u<N;++u) if(!seen[u] && undirected_visit(g,u,-1,seen)) return true;
    return false;
}
static inline bool directed_visit(const Graph *g,unsigned u,unsigned color[N]) {
    color[u]=1;
    for(unsigned v=0;v<N;++v) if(g->edge[u][v]) {
        if(color[v]==1 || (color[v]==0 && directed_visit(g,v,color))) return true;
    }
    color[u]=2; return false;
}
static inline bool directed_cycle(const Graph *g) {
    unsigned color[N]={0};
    for(unsigned u=0;u<N;++u) if(!color[u] && directed_visit(g,u,color)) return true;
    return false;
}
static inline bool bipartite(const Graph *g) {
    int color[N]; for(unsigned i=0;i<N;++i) color[i]=-1;
    for(unsigned s=0;s<N;++s) if(color[s]<0) {
        unsigned q[N],h=0,t=0; color[s]=0; q[t++]=s;
        while(h<t) { unsigned u=q[h++];
            for(unsigned v=0;v<N;++v) if(g->edge[u][v]) {
                if(color[v]<0) { color[v]=1-color[u]; q[t++]=v; }
                else if(color[u]==color[v]) return false;
            }
        }
    }
    return true;
}
static inline Weighted weighted(void) {
    Weighted g;
    for(unsigned i=0;i<N;++i) for(unsigned j=0;j<N;++j) g.w[i][j]=INF;
    return g;
}
/* All finite edge weights in these exercises are in [-100,100]. */
static inline bool weight(Weighted *g,unsigned u,unsigned v,int w) {
    if(u>=N || v>=N || w<-100 || w>100) return false;
    g->w[u][v]=w; return true;
}
static inline bool dijkstra(const Weighted *g,unsigned s,int d[N],int p[N]) {
    if(s>=N) return false;
    for(unsigned u=0;u<N;++u) for(unsigned v=0;v<N;++v) if(g->w[u][v]<0) return false;
    bool done[N]={false}; for(unsigned i=0;i<N;++i) { d[i]=INF; p[i]=-1; } d[s]=0;
    for(unsigned step=0;step<N;++step) {
        unsigned u=N;
        for(unsigned i=0;i<N;++i) if(!done[i] && d[i]<INF && (u==N || d[i]<d[u])) u=i;
        if(u==N) break;
        done[u]=true;
        for(unsigned v=0;v<N;++v) if(!done[v] && g->w[u][v]!=INF && d[u]+g->w[u][v]<d[v]) {
            d[v]=d[u]+g->w[u][v]; p[v]=(int)u;
        }
    }
    return true;
}
static inline size_t path(const int p[N],unsigned s,unsigned v,unsigned out[N]) {
    unsigned reverse[N]; size_t n=0;
    if(s>=N || v>=N) return 0;
    while(n<N) {
        reverse[n++]=v;
        if(v==s) { for(size_t i=0;i<n;++i) out[i]=reverse[n-1-i]; return n; }
        if(p[v]<0 || p[v]>=N) return 0;
        v=(unsigned)p[v];
    }
    return 0;
}
static inline bool bellman(const Weighted *g,unsigned s,int d[N]) {
    if(s>=N) return false;
    for(unsigned i=0;i<N;++i) d[i]=INF;
    d[s]=0;
    for(unsigned step=1;step<N;++step)
        for(unsigned u=0;u<N;++u) for(unsigned v=0;v<N;++v)
            if(d[u]!=INF && g->w[u][v]!=INF && d[u]+g->w[u][v]<d[v]) d[v]=d[u]+g->w[u][v];
    for(unsigned u=0;u<N;++u) for(unsigned v=0;v<N;++v)
        if(d[u]!=INF && g->w[u][v]!=INF && d[u]+g->w[u][v]<d[v]) return false;
    return true;
}
static inline void floyd(const Weighted *g,int d[N][N]) {
    memcpy(d,g->w,sizeof g->w);
    for(unsigned i=0;i<N;++i) if(d[i][i]>0) d[i][i]=0;
    for(unsigned k=0;k<N;++k) for(unsigned i=0;i<N;++i) for(unsigned j=0;j<N;++j)
        if(d[i][k]!=INF && d[k][j]!=INF && d[i][k]+d[k][j]<d[i][j]) d[i][j]=d[i][k]+d[k][j];
}
/* On failure, output contains only a partial order; caller must not use it. */
static inline bool topo(const Graph *g,unsigned order[N]) {
    unsigned degree[N]={0},q[N],h=0,t=0;
    for(unsigned u=0;u<N;++u) for(unsigned v=0;v<N;++v) if(g->edge[u][v]) ++degree[v];
    for(unsigned v=0;v<N;++v) if(!degree[v]) q[t++]=v;
    while(h<t) { unsigned u=q[h]; order[h++]=u;
        for(unsigned v=0;v<N;++v) if(g->edge[u][v] && --degree[v]==0) q[t++]=v;
    }
    return t==N;
}
static inline unsigned uf_find(unsigned p[N],unsigned u) {
    while(p[u]!=u) { p[u]=p[p[u]]; u=p[u]; } return u;
}
static inline bool uf_union(unsigned p[N],unsigned sz[N],unsigned a,unsigned b) {
    a=uf_find(p,a); b=uf_find(p,b); if(a==b) return false;
    if(sz[a]<sz[b]) { unsigned x=a;a=b;b=x; }
    p[b]=a; sz[a]+=sz[b]; return true;
}
#endif
