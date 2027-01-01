/* Exercise 767: Prefix-sum interval query */
#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
enum{N=8};static void build(const int *a,int64_t *p){p[0]=0;for(size_t i=0;i<N;++i)p[i+1]=p[i]+a[i];}
static bool query(const int64_t *p,size_t l,size_t r,int64_t *out){if(l>r||r>N||!out)return false;*out=p[r]-p[l];return true;}
int main(void){int a[N]={3,-2,7,1,6,-4,5,9};int64_t p[N+1],v;build(a,p);unsigned n=0;for(size_t l=0;l<=N;++l)for(size_t r=l;r<=N;++r){int64_t s=0;for(size_t i=l;i<r;++i)s+=a[i];assert(query(p,l,r,&v)&&v==s);++n;}v=99;assert(!query(p,0,N+1,&v)&&v==99);printf("%u range sums; rollback: PASS\n",n);return 0;}
