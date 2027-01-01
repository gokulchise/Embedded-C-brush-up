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
static pthread_mutex_t m=PTHREAD_MUTEX_INITIALIZER;
static pthread_cond_t cv=PTHREAD_COND_INITIALIZER;
static bool stop,started,finished;
static void *worker(void *arg) {
    (void)arg;
    P(pthread_mutex_lock(&m));
    started=true;
    P(pthread_cond_broadcast(&cv));
    while(!stop)P(pthread_cond_wait(&cv,&m));
    finished=true;
    P(pthread_mutex_unlock(&m));
    return NULL;
}
int main(void) {
    pthread_t t;
    P(pthread_create(&t,NULL,worker,NULL));
    P(pthread_mutex_lock(&m));
    while(!started)P(pthread_cond_wait(&cv,&m));
    stop=true;
    P(pthread_cond_broadcast(&cv));
    P(pthread_mutex_unlock(&m));
    P(pthread_join(t,NULL));
    CHECK(finished);
    P(pthread_cond_destroy(&cv));
    P(pthread_mutex_destroy(&m));
    puts("Worker awakened, stopped, joined; cleanup PASS");
    return 0;
}
