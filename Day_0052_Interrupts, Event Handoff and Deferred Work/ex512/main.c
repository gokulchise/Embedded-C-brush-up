#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdatomic.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"FAIL %s:%d %s\n",__FILE__,__LINE__,#x); exit(EXIT_FAILURE); } } while(0)
typedef struct
{
    unsigned a[4];
    size_t n;
}
Queue;
static size_t isr(Queue *q, const unsigned *hw, size_t n)
{
    size_t k=0;
    while(k<n&&k<2&&q->n<4)q->a[q->n++]=hw[k++];
    return k;
}
int main(void)
{
    Queue q=
    {
        0
    };
    unsigned hw[]=
    {
        1, 2, 3, 4, 5
    };
    CHECK(isr(&q, hw, 5)==2);
    CHECK(isr(&q, hw+2, 3)==2);
    CHECK(isr(&q, hw+4, 1)==0);
    for(size_t i=0;i<4;i++)CHECK(q.a[i]==i+1);
    q.n=0;
    CHECK(isr(&q, hw+4, 1)==1&&q.a[0]==5);
    puts("ISR budget=2; full FIFO and deferred drain: PASS");
}
