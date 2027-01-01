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
static pthread_mutex_t a=PTHREAD_MUTEX_INITIALIZER,b=PTHREAD_MUTEX_INITIALIZER;
static bool acquire_pair(void) {
    int rc=pthread_mutex_trylock(&a);
    if(rc==EBUSY)return false;
    P(rc);
    rc=pthread_mutex_trylock(&b);
    if(rc!=0) {
        P(pthread_mutex_unlock(&a));
        CHECK(rc==EBUSY);
        return false;
    }
    return true;
}
static void *worker(void *arg) {
    (void)arg;
    CHECK(!acquire_pair());
    P(pthread_mutex_trylock(&a));
    P(pthread_mutex_unlock(&a));
    return NULL;
}
int main(void) {
    pthread_t t;
    P(pthread_mutex_lock(&b));
    P(pthread_create(&t,NULL,worker,NULL));
    P(pthread_join(t,NULL));
    P(pthread_mutex_unlock(&b));
    CHECK(acquire_pair());
    P(pthread_mutex_unlock(&b));
    P(pthread_mutex_unlock(&a));
    P(pthread_mutex_destroy(&a));
    P(pthread_mutex_destroy(&b));
    puts("Second-lock contention; rollback and retry PASS");
    return 0;
}
