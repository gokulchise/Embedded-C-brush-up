/* Exercise 774: Sparse table immutable range minimum */
#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
enum{N=8,L=4};static int min(int a,int b){return a<b?a:b;}
int main(void){int a[N]={8,3,7,-2,5,0,9,1},t[L][N]={0};size_t lg[N+1]={0};for(size_t i=2;i<=N;++i)lg[i]=1+lg[i/2];for(size_t i=0;i<N;++i)t[0][i]=a[i];for(size_t k=1;k<L;++k){size_t w=(size_t)1<<k;for(size_t i=0;i+w<=N;++i)t[k][i]=min(t[k-1][i],t[k-1][i+w/2]);}unsigned c=0;for(size_t l=0;l<N;++l)for(size_t r=l+1;r<=N;++r){size_t k=lg[r-l],w=(size_t)1<<k;int m=INT_MAX;for(size_t i=l;i<r;++i)m=min(m,a[i]);assert(min(t[k][l],t[k][r-w])==m);++c;}printf("%u static minimum queries: PASS\n",c);return 0;}
