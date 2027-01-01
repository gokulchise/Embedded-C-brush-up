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
typedef struct {
    int value;
    unsigned tick;
} Measurement;
static Measurement data;
static atomic_bool ready=ATOMIC_VAR_INIT(false);
static void *producer(void *arg) {
    (void)arg;
    data=(Measurement) {
        365,100U
    };
    atomic_store_explicit(&ready,true,memory_order_release);
    return NULL;
}
static void *consumer(void *arg) {
    (void)arg;
    while(!atomic_load_explicit(&ready,memory_order_acquire))sched_yield();
    CHECK(data.value==365&&data.tick==100U);
    return NULL;
}
int main(void) {
    pthread_t p,c;
    P(pthread_create(&c,NULL,consumer,NULL));
    P(pthread_create(&p,NULL,producer,NULL));
    P(pthread_join(p,NULL));
    P(pthread_join(c,NULL));
    puts("Measurement=365 tick=100; publication PASS");
    return 0;
}
