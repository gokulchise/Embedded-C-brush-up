/* Exercise 669: Double-ended circular queue */
#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>

enum{CAP=4};typedef struct{int a[CAP];size_t h,n;}Deque;
static bool push(Deque*q,bool front,int v){if(q->n==CAP)return false;if(front)q->h=(q->h+CAP-1)%CAP;q->a[front?q->h:(q->h+q->n)%CAP]=v;++q->n;return true;}
static bool pop(Deque*q,bool front,int*v){if(!q->n||!v)return false;*v=q->a[front?q->h:(q->h+q->n-1)%CAP];if(front)q->h=(q->h+1)%CAP;--q->n;return true;}
int main(void){for(unsigned h=0;h<65536U;++h){unsigned d=h;Deque q={0};int a[CAP],v;size_t n=0;for(unsigned i=0;i<8;++i){unsigned op=d%4U;d/=4U;bool front=(op%2U)==0;if(op<2){bool ok=push(&q,front,(int)i);assert(ok==(n<CAP));if(ok){if(front)memmove(a+1,a,n*sizeof *a);a[front?0:n]=(int)i;++n;}}else{bool ok=pop(&q,front,&v);assert(ok==(n>0));if(ok){assert(v==a[front?0:n-1]);--n;if(front)memmove(a,a+1,n*sizeof *a);}}assert(n==q.n);for(size_t k=0;k<n;++k)assert(a[k]==q.a[(q.h+k)%CAP]);}}puts("65536 histories; 524288 deque transitions: PASS");}
