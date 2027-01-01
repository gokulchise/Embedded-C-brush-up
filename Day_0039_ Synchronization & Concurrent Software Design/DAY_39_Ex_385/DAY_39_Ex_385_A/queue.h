#ifndef QUEUE_H
#define QUEUE_H
#define CAP 4U
typedef struct {
    pthread_mutex_t m;
    pthread_cond_t readable,writable;
    unsigned data[CAP];
    size_t head,tail,n,waiting_push,waiting_pop;
    bool closed;
} Queue;
static inline void q_init(Queue *q) {
    q->head=0;
    q->tail=0;
    q->n=0;
    q->waiting_push=0;
    q->waiting_pop=0;
    q->closed=false;
    P(pthread_mutex_init(&q->m,NULL));
    P(pthread_cond_init(&q->readable,NULL));
    P(pthread_cond_init(&q->writable,NULL));
}
static inline bool q_push(Queue *q,unsigned v) {
    P(pthread_mutex_lock(&q->m));
    while(q->n==CAP&&!q->closed) {
        ++q->waiting_push;
        P(pthread_cond_wait(&q->writable,&q->m));
        --q->waiting_push;
    }
    bool ok=!q->closed;
    if(ok) {
        q->data[q->head]=v;
        q->head=(q->head+1U)%CAP;
        ++q->n;
        P(pthread_cond_signal(&q->readable));
    }
    P(pthread_mutex_unlock(&q->m));
    return ok;
}
static inline bool q_pop(Queue *q,unsigned *v) {
    P(pthread_mutex_lock(&q->m));
    while(q->n==0U&&!q->closed) {
        ++q->waiting_pop;
        P(pthread_cond_wait(&q->readable,&q->m));
        --q->waiting_pop;
    }
    bool ok=q->n!=0U;
    if(ok) {
        *v=q->data[q->tail];
        q->tail=(q->tail+1U)%CAP;
        --q->n;
        P(pthread_cond_signal(&q->writable));
    }
    P(pthread_mutex_unlock(&q->m));
    return ok;
}
static inline void q_close(Queue *q) {
    P(pthread_mutex_lock(&q->m));
    q->closed=true;
    P(pthread_cond_broadcast(&q->readable));
    P(pthread_cond_broadcast(&q->writable));
    P(pthread_mutex_unlock(&q->m));
}
static inline void q_destroy(Queue *q) {
    P(pthread_cond_destroy(&q->readable));
    P(pthread_cond_destroy(&q->writable));
    P(pthread_mutex_destroy(&q->m));
}
#endif
