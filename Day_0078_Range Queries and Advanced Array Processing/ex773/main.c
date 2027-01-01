/* Exercise 773: Segment tree range minimum */
#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
enum{N=8};static int min(int a,int b){return a<b?a:b;}
static void set(int *t,size_t i,int v){i+=N;t[i]=v;for(i/=2;i;i/=2)t[i]=min(t[2*i],t[2*i+1]);}
static int query(const int *t,size_t l,size_t r){int m=INT_MAX;for(l+=N,r+=N;l<r;l/=2,r/=2){if(l%2)m=min(m,t[l++]);if(r%2)m=min(m,t[--r]);}return m;}
int main(void){int t[2*N],a[N];for(size_t i=0;i<2*N;++i)t[i]=INT_MAX;for(size_t i=0;i<N;++i){a[i]=(int)i;set(t,i,a[i]);}unsigned c=0;for(size_t s=0;s<24;++s){size_t i=s%N;a[i]=15-(int)s;set(t,i,a[i]);for(size_t l=0;l<N;++l)for(size_t r=l+1;r<=N;++r){int m=INT_MAX;for(size_t j=l;j<r;++j)m=min(m,a[j]);assert(query(t,l,r)==m);++c;}}printf("%u minimum queries: PASS\n",c);return 0;}
