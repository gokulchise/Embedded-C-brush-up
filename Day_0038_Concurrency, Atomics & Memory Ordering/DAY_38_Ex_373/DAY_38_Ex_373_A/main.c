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
    int value;
} State;
static void publish(State *s) {
    P(pthread_mutex_lock(&s->m));
    s->value=3500;
    s->ready=true;
    P(pthread_cond_signal(&s->cv));
    P(pthread_mutex_unlock(&s->m));
}
static void *waiter(void *arg) {
    State *s=arg;
    P(pthread_mutex_lock(&s->m));
    while(!s->ready) P(pthread_cond_wait(&s->cv,&s->m));
    CHECK(s->value==3500);
    P(pthread_mutex_unlock(&s->m));
    return NULL;
}
int main(void) {
    for(unsigned early=0;early<2;early++) {
        State s= {
            .m=PTHREAD_MUTEX_INITIALIZER,.cv=PTHREAD_COND_INITIALIZER
        };
        pthread_t t;
        if(early)publish(&s);
        P(pthread_create(&t,NULL,waiter,&s));
        if(!early)publish(&s);
        P(pthread_join(t,NULL));
        P(pthread_cond_destroy(&s.cv));
        P(pthread_mutex_destroy(&s.m));
    }
    puts("Predicate wait and early publication: PASS");
    return 0;
}
