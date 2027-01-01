#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdatomic.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"FAIL %s:%d %s\n",__FILE__,__LINE__,#x); exit(EXIT_FAILURE); } } while(0)
#define N 8U
typedef struct
{
    uint8_t data[N];
    atomic_uint head, tail, lost;
}
Ring;
static bool push(Ring *r, uint8_t v)
{
    unsigned h=atomic_load_explicit(&r->head, memory_order_relaxed), next=(h+1)%N;
    if(next==atomic_load_explicit(&r->tail, memory_order_acquire))return false;
    r->data[h]=v;
    atomic_store_explicit(&r->head, next, memory_order_release);
    return true;
}
static bool pop(Ring *r, uint8_t *v)
{
    unsigned t=atomic_load_explicit(&r->tail, memory_order_relaxed);
    if(t==atomic_load_explicit(&r->head, memory_order_acquire))return false;
    *v=r->data[t];
    atomic_store_explicit(&r->tail, (t+1)%N, memory_order_release);
    return true;
}
static size_t isr(Ring *r, const uint8_t *p, size_t n)
{
    size_t k=n<3?n:3;
    for(size_t i=0;i<k;i++)if(!push(r, p[i]))
    {
        unsigned old=atomic_load_explicit(&r->lost, memory_order_relaxed);
        if(old<UINT32_MAX)atomic_store_explicit(&r->lost, old+1, memory_order_relaxed);
    }
    return k;
}
static size_t drain(Ring *r, uint8_t out[2])
{
    size_t n=0;
    while(n<2&&pop(r, &out[n]))++n;
    return n;
}
int main(void)
{
    Ring r;
    atomic_init(&r.head, 0);
    atomic_init(&r.tail, 0);
    atomic_init(&r.lost, 0);
    uint8_t a[]=
    {
        0, 1, 2, 3, 4, 5, 6, 7, 8
    }, out[2];
    for(size_t i=0;i<9;i+=3)CHECK(isr(&r, a+i, 9-i)==3);
    CHECK(atomic_load(&r.lost)==2);
    unsigned count=0;
    size_t n;
    while((n=drain(&r, out))!=0)for(size_t i=0;i<n;i++)
    {
        CHECK(out[i]==count);
        ++count;
    }
    CHECK(count==7);
    CHECK(isr(&r, a+7, 2)==2);
    CHECK(drain(&r, out)==2&&out[0]==7&&out[1]==8);
    printf("ISR budget=3 foreground=2; 7 queued, 2 lost; FIFO and wrap: PASS\n");
}
