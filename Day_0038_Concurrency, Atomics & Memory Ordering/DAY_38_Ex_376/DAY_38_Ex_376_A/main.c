#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdatomic.h>
#include <pthread.h>
#include <sched.h>
#include <errno.h>
#include <time.h>
#include <limits.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"FAIL %s:%d: %s\n",__FILE__,__LINE__,#x); exit(EXIT_FAILURE); } } while(0)
#define P(call) CHECK((call)==0)
#define N 8U
typedef struct {
    unsigned data[N];
    atomic_uint head,tail;
} Ring;
static void init(Ring *r) {
    atomic_init(&r->head,0U);
    atomic_init(&r->tail,0U);
}
static bool push(Ring *r,unsigned value) {
    unsigned h=atomic_load_explicit(&r->head,memory_order_relaxed);
    unsigned next=(h+1U)%N;
    if(next==atomic_load_explicit(&r->tail,memory_order_acquire))return false;
    r->data[h]=value;
    atomic_store_explicit(&r->head,next,memory_order_release);
    return true;
}
static bool pop(Ring *r,unsigned *out) {
    unsigned t=atomic_load_explicit(&r->tail,memory_order_relaxed);
    if(t==atomic_load_explicit(&r->head,memory_order_acquire))return false;
    *out=r->data[t];
    atomic_store_explicit(&r->tail,(t+1U)%N,memory_order_release);
    return true;
}
static void *producer(void *arg) {
    Ring *r=arg;
    for(unsigned i=0;i<100000U;i++)while(!push(r,i))sched_yield();
    return NULL;
}
static void *consumer(void *arg) {
    Ring *r=arg;
    for(unsigned i=0;i<100000U;i++) {
        unsigned v;
        while(!pop(r,&v))sched_yield();
        CHECK(v==i);
    }
    return NULL;
}
int main(void) {
    Ring r;
    init(&r);
    unsigned v=99;
    CHECK(!pop(&r,&v)&&v==99U);
    for(unsigned i=0;i<N-1U;i++)CHECK(push(&r,i));
    CHECK(!push(&r,8));
    for(unsigned i=0;i<N-1U;i++)CHECK(pop(&r,&v)&&v==i);
    pthread_t p,c;
    P(pthread_create(&p,NULL,producer,&r));
    P(pthread_create(&c,NULL,consumer,&r));
    P(pthread_join(p,NULL));
    P(pthread_join(c,NULL));
    CHECK(!pop(&r,&v));
    puts("Capacity=7; 100000 FIFO transfers; full/empty/wrap PASS");
    return 0;
}
