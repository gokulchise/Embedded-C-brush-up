#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <inttypes.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"FAIL %s:%d: %s\n",__FILE__,__LINE__,#x); exit(EXIT_FAILURE); } } while (0)
#define CAP 3U
typedef struct { unsigned a[CAP],head,n;uint32_t lost;} Queue;
static bool push(Queue *q,unsigned x){if(q->n==CAP){if(q->lost<UINT32_MAX)++q->lost;return false;}q->a[(q->head+q->n)%CAP]=x;++q->n;return true;}
static bool pop(Queue *q,unsigned *x){if(!q->n||!x)return false;*x=q->a[q->head];q->head=(q->head+1U)%CAP;--q->n;return true;}
int main(void){Queue q={0};unsigned x=0;for(unsigned i=1;i<=3;++i)CHECK(push(&q,i));CHECK(!push(&q,4)&&q.lost==1);CHECK(pop(&q,&x)&&x==1);CHECK(push(&q,5));CHECK(pop(&q,&x)&&x==2);CHECK(pop(&q,&x)&&x==3);CHECK(pop(&q,&x)&&x==5);CHECK(!pop(&q,&x));puts("FIFO wrap, rejected event and loss count=1: PASS");}
