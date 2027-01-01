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
static unsigned slot;
static atomic_bool full=ATOMIC_VAR_INIT(false);
static void *producer(void *arg) {
    (void)arg;
    for(unsigned i=1;i<=10000U;i++) {
        while(atomic_load_explicit(&full,memory_order_acquire))sched_yield();
        slot=i;
        atomic_store_explicit(&full,true,memory_order_release);
    }
    return NULL;
}
static void *consumer(void *arg) {
    (void)arg;
    for(unsigned i=1;i<=10000U;i++) {
        while(!atomic_load_explicit(&full,memory_order_acquire))sched_yield();
        CHECK(slot==i);
        atomic_store_explicit(&full,false,memory_order_release);
    }
    return NULL;
}
int main(void) {
    pthread_t p,c;
    P(pthread_create(&p,NULL,producer,NULL));
    P(pthread_create(&c,NULL,consumer,NULL));
    P(pthread_join(p,NULL));
    P(pthread_join(c,NULL));
    CHECK(!atomic_load(&full));
    puts("10000 ordered mailbox transfers; PASS");
    return 0;
}
