/* Exercise 664: Iterative depth-first reachability */
#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>

enum { N=6 };
static unsigned reachable(const unsigned a[N],unsigned start){unsigned st[N],seen=1U<<start;size_t n=0;st[n++]=start;while(n){unsigned u=st[--n];for(unsigned v=0;v<N;++v){unsigned bit=1U<<v;if((a[u]&bit)&&!(seen&bit)){seen|=bit;st[n++]=v;}}}return seen;}
int main(void){const unsigned a[N]={6U,8U,1U,16U,8U,0U};assert(reachable(a,0)==31U);assert(reachable(a,5)==32U);for(unsigned u=0;u<N;++u){unsigned ref=1U<<u;for(unsigned k=0;k<N;++k)for(unsigned v=0;v<N;++v)if(ref&(1U<<v))ref|=a[v];assert(reachable(a,u)==ref);}puts("6 roots; cycles and isolated vertex: PASS");}
