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
#include "queue.h"
static void *blocked_push(void *arg) {
    Queue *q=arg;
    CHECK(!q_push(q,99U));
    return NULL;
}
static void *blocked_pop(void *arg) {
    Queue *q=arg;
    unsigned v=42;
    CHECK(!q_pop(q,&v)&&v==42U);
    return NULL;
}
static void wait_blocked(Queue *q,bool push) {
    for(;;) {
        P(pthread_mutex_lock(&q->m));
        bool waiting=(push?q->waiting_push:q->waiting_pop)>0U;
        P(pthread_mutex_unlock(&q->m));
        if(waiting)return;
        sched_yield();
    }
}
int main(void) {
    Queue q;
    q_init(&q);
    for(unsigned i=0;i<CAP;i++)CHECK(q_push(&q,i));
    pthread_t t;
    P(pthread_create(&t,NULL,blocked_push,&q));
    wait_blocked(&q,true);
    q_close(&q);
    P(pthread_join(t,NULL));
    unsigned v;
    for(unsigned i=0;i<CAP;i++)CHECK(q_pop(&q,&v)&&v==i);
    CHECK(!q_pop(&q,&v)&&!q_push(&q,5));
    q_destroy(&q);
    q_init(&q);
    P(pthread_create(&t,NULL,blocked_pop,&q));
    wait_blocked(&q,false);
    q_close(&q);
    P(pthread_join(t,NULL));
    q_destroy(&q);
    puts("Close rejects pushes, drains FIFO, ends empty pop: PASS");
    return 0;
}
