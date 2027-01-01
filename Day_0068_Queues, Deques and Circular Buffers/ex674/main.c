/* Exercise 674: Monotonic sequence-counter ring */
#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>

enum{CAP=8};typedef struct{int a[CAP];uint32_t w,r;}Ring;
static bool push(Ring*q,int v){if((uint32_t)(q->w-q->r)==CAP)return false;q->a[q->w&(CAP-1U)]=v;++q->w;return true;}
static bool pop(Ring*q,int*v){if(q->w==q->r||!v)return false;*v=q->a[q->r&(CAP-1U)];++q->r;return true;}
int main(void){for(uint32_t k=0;k<16;++k){Ring q={.w=UINT32_MAX-k,.r=UINT32_MAX-k};int v;for(int i=0;i<CAP;++i)assert(push(&q,i));assert(!push(&q,99));for(int i=0;i<CAP;++i)assert(pop(&q,&v)&&v==i);assert(!pop(&q,&v)&&q.r==q.w);}puts("16 starting positions near wrap; full/empty FIFO: PASS");}
