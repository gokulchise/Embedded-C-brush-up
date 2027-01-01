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
static atomic_flag flag=ATOMIC_FLAG_INIT;
static bool try_lock(void) {
    return !atomic_flag_test_and_set_explicit(&flag,memory_order_acquire);
}
static void unlock(void) {
    atomic_flag_clear_explicit(&flag,memory_order_release);
}
static void *contender(void *arg) {
    (void)arg;
    CHECK(!try_lock());
    return NULL;
}
int main(void) {
    pthread_t t;
    CHECK(try_lock());
    CHECK(!try_lock());
    P(pthread_create(&t,NULL,contender,NULL));
    P(pthread_join(t,NULL));
    unlock();
    CHECK(try_lock());
    unlock();
    puts("Try-lock contention and reacquisition: PASS");
    return 0;
}
