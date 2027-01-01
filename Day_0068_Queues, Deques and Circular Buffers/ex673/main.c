/* Exercise 673: FIFO queue implemented with two stacks */
#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>

enum{CAP=4};typedef struct{int in[CAP],out[CAP];size_t ni,no;unsigned moves;}Queue;
static bool push(Queue*q,int v){if(q->ni+q->no==CAP)return false;q->in[q->ni++]=v;return true;}
static bool pop(Queue*q,int*v){if(!v||q->ni+q->no==0)return false;if(!q->no)while(q->ni){q->out[q->no++]=q->in[--q->ni];++q->moves;}*v=q->out[--q->no];return true;}
int main(void){for(unsigned h=0;h<1024U;++h){Queue q={0};int ref[CAP],v;size_t n=0;unsigned inserted=0;for(unsigned i=0;i<10;++i){if(h&(1U<<i)){bool ok=push(&q,(int)i);assert(ok==(n<CAP));if(ok){ref[n++]=(int)i;++inserted;}}else{bool ok=pop(&q,&v);assert(ok==(n>0));if(ok){assert(v==ref[0]);--n;memmove(ref,ref+1,n*sizeof *ref);}}assert(q.ni+q.no==n&&q.moves<=inserted);}}puts("1024 histories; FIFO and transfer bound: PASS");}
