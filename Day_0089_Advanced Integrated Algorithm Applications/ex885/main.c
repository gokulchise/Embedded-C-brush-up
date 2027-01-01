#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>

/* Fault-aware shortest-hop routing */
enum{N=5};typedef struct{bool e[N][N];} Graph;
static bool route(const Graph *g,unsigned s,unsigned t,unsigned failed,unsigned *out){if(!out||s>=N||t>=N||s==failed||t==failed)return false;unsigned q[N],first[N]={0};bool seen[N]={0};size_t h=0,n=0;q[n++]=s;seen[s]=true;first[s]=s;while(h<n){unsigned u=q[h++];if(u==t){*out=first[u];return true;}for(unsigned v=0;v<N;v++)if(v!=failed&&g->e[u][v]&&!seen[v]){seen[v]=true;first[v]=u==s?v:first[u];q[n++]=v;}}return false;}

int main(void)
{
Graph g={0};unsigned e[][2]={{0,1},{1,2},{0,3},{3,4},{4,2}};for(size_t i=0;i<5;i++){unsigned u=e[i][0],v=e[i][1];g.e[u][v]=g.e[v][u]=true;}unsigned expected[]={99,3,99,1,1,1};for(unsigned f=0;f<=5;f++){unsigned v=99;assert(route(&g,0,2,f,&v)==(expected[f]!=99)&&v==expected[f]);}puts("6 fault scenarios; alternate route and rollback: PASS");
return 0;
}
