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
#include "queue.h"
#define JOBS 10000U
#define WORKERS 3U
typedef struct {
    Queue queue;
    atomic_uint seen[JOBS];
} Pool;
typedef struct {
    Pool *pool;
    unsigned count;
    uint64_t sum;
} Worker;
static void *run(void *arg) {
    Worker *w=arg;
    unsigned id;
    while(q_pop(&w->pool->queue,&id)) {
        CHECK(id<JOBS);
        CHECK(atomic_fetch_add_explicit(&w->pool->seen[id],1U,memory_order_relaxed)==0U);
        ++w->count;
        w->sum+=id;
    }
    return NULL;
}
int main(void) {
    static Pool p;
    q_init(&p.queue);
    for(size_t i=0;i<JOBS;i++)atomic_init(&p.seen[i],0U);
    pthread_t t[WORKERS];
    Worker w[WORKERS];
    for(size_t i=0;i<WORKERS;i++) {
        w[i]=(Worker) {
            &p,0,0
        };
        P(pthread_create(&t[i],NULL,run,&w[i]));
    }
    for(unsigned i=0;i<JOBS;i++)CHECK(q_push(&p.queue,i));
    q_close(&p.queue);
    CHECK(!q_push(&p.queue,0));
    unsigned count=0;
    uint64_t sum=0;
    for(size_t i=0;i<WORKERS;i++) {
        P(pthread_join(t[i],NULL));
        count+=w[i].count;
        sum+=w[i].sum;
    }
    for(size_t i=0;i<JOBS;i++)CHECK(atomic_load(&p.seen[i])==1U);
    CHECK(count==JOBS&&sum==UINT64_C(49995000));
    q_destroy(&p.queue);
    puts("3 workers; 10000 jobs; sum=49995000; exactly once and drain PASS");
    return 0;
}
