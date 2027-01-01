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
static atomic_uint count = ATOMIC_VAR_INIT(0U);
static void *worker(void *arg) {
    (void)arg;
    for(unsigned i=0;i<25000U;i++) atomic_fetch_add_explicit(&count,1U,memory_order_relaxed);
    return NULL;
}
int main(void) {
    pthread_t t[4];
    for(size_t i=0;i<4;i++) P(pthread_create(&t[i],NULL,worker,NULL));
    for(size_t i=0;i<4;i++) P(pthread_join(t[i],NULL));
    CHECK(atomic_load_explicit(&count,memory_order_relaxed)==100000U);
    puts("4 workers: count=100000; PASS");
    return 0;
}
