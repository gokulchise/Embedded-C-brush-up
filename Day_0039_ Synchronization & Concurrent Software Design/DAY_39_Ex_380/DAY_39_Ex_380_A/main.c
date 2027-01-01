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
#define LIMIT 3U
static pthread_mutex_t m=PTHREAD_MUTEX_INITIALIZER;
static pthread_cond_t cv=PTHREAD_COND_INITIALIZER;
static unsigned credits;
static atomic_uint consumed=ATOMIC_VAR_INIT(0U);
static bool give(void) {
    P(pthread_mutex_lock(&m));
    bool ok=credits<LIMIT;
    if(ok) {
        ++credits;
        P(pthread_cond_signal(&cv));
    }
    P(pthread_mutex_unlock(&m));
    return ok;
}
static void *take(void *arg) {
    (void)arg;
    P(pthread_mutex_lock(&m));
    while(credits==0U)P(pthread_cond_wait(&cv,&m));
    --credits;
    P(pthread_mutex_unlock(&m));
    atomic_fetch_add(&consumed,1U);
    return NULL;
}
int main(void) {
    for(unsigned i=0;i<LIMIT;i++)CHECK(give());
    CHECK(!give());
    pthread_t t[4];
    for(size_t i=0;i<4;i++)P(pthread_create(&t[i],NULL,take,NULL));
    while(atomic_load(&consumed)<3U)sched_yield();
    CHECK(give());
    for(size_t i=0;i<4;i++)P(pthread_join(t[i],NULL));
    CHECK(credits==0U&&atomic_load(&consumed)==4U);
    P(pthread_cond_destroy(&cv));
    P(pthread_mutex_destroy(&m));
    puts("4 credits consumed; capacity and wait PASS");
    return 0;
}
