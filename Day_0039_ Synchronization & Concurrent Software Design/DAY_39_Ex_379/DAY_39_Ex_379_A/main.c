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
    pthread_mutex_t m;
    pthread_cond_t cv;
    bool ready;
} State;
static bool wait_ready(State *s,const struct timespec *deadline) {
    P(pthread_mutex_lock(&s->m));
    while(!s->ready) {
        int rc=pthread_cond_timedwait(&s->cv,&s->m,deadline);
        if(rc==ETIMEDOUT)break;
        P(rc);
    }
    bool ok=s->ready;
    P(pthread_mutex_unlock(&s->m));
    return ok;
}
int main(void) {
    State s= {
        .m=PTHREAD_MUTEX_INITIALIZER,.ready=false
    };
    pthread_condattr_t attr;
    P(pthread_condattr_init(&attr));
    P(pthread_condattr_setclock(&attr,CLOCK_MONOTONIC));
    P(pthread_cond_init(&s.cv,&attr));
    P(pthread_condattr_destroy(&attr));
    struct timespec end;
    P(clock_gettime(CLOCK_MONOTONIC,&end));
    end.tv_nsec+=10000000L;
    if(end.tv_nsec>=1000000000L) {
        end.tv_nsec-=1000000000L;
        ++end.tv_sec;
    }
    CHECK(!wait_ready(&s,&end));
    P(pthread_mutex_lock(&s.m));
    s.ready=true;
    P(pthread_cond_signal(&s.cv));
    P(pthread_mutex_unlock(&s.m));
    CHECK(wait_ready(&s,&end));
    P(pthread_cond_destroy(&s.cv));
    P(pthread_mutex_destroy(&s.m));
    puts("Monotonic deadline timeout and already-ready predicate: PASS");
    return 0;
}
