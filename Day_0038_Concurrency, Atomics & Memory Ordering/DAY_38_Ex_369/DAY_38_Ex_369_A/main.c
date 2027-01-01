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
static atomic_uint counter = ATOMIC_VAR_INIT(0U);
static bool increment(void) {
    unsigned old=atomic_load_explicit(&counter,memory_order_relaxed);
    while(old<1000U) {
        if(atomic_compare_exchange_weak_explicit(&counter,&old,old+1U,memory_order_relaxed,memory_order_relaxed)) return true;
    }
    return false;
}
static void *worker(void *arg) {
    (void)arg;
    for(unsigned i=0;i<600U;i++) (void)increment();
    return NULL;
}
int main(void) {
    pthread_t a,b;
    P(pthread_create(&a,NULL,worker,NULL));
    P(pthread_create(&b,NULL,worker,NULL));
    P(pthread_join(a,NULL));
    P(pthread_join(b,NULL));
    CHECK(atomic_load(&counter)==1000U&&!increment());
    puts("Saturating counter=1000; PASS");
    return 0;
}
