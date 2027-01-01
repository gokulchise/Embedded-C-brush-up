/* Exercise 667: Count-based circular FIFO */
#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>

enum{CAP=4};typedef struct{int a[CAP];size_t head,n;}Queue;
static bool push(Queue*q,int v){if(q->n==CAP)return false;q->a[(q->head+q->n)%CAP]=v;++q->n;return true;}
static bool pop(Queue*q,int*v){if(!q->n||!v)return false;*v=q->a[q->head];q->head=(q->head+1)%CAP;--q->n;return true;}
int main(void){for(unsigned h=0;h<1024U;++h){Queue q={0};int ref[CAP],v=99;size_t n=0;for(unsigned i=0;i<10;++i){if(h&(1U<<i)){bool ok=push(&q,(int)i);assert(ok==(n<CAP));if(ok)ref[n++]=(int)i;}else{bool ok=pop(&q,&v);assert(ok==(n>0));if(ok){assert(v==ref[0]);--n;memmove(ref,ref+1,n*sizeof *ref);}}assert(q.n==n&&q.head<CAP);}}puts("1024 histories; 10240 FIFO checks: PASS");}
