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
    atomic_uint refs;
    unsigned values[2];
} Object;
typedef struct {
    Object *obj;
    unsigned index;
} Arg;
static atomic_uint destroyed=ATOMIC_VAR_INIT(0U);
static void release(Object *o) {
    unsigned prior=atomic_fetch_sub_explicit(&o->refs,1U,memory_order_acq_rel);
    CHECK(prior>0U);
    if(prior==1U) {
        CHECK(o->values[0]==100U&&o->values[1]==200U);
        free(o);
        atomic_fetch_add_explicit(&destroyed,1U,memory_order_relaxed);
    }
}
static void *worker(void *arg) {
    Arg *a=arg;
    Object *o=a->obj;
    o->values[a->index]=(a->index+1U)*100U;
    release(o);
    return NULL;
}
int main(void) {
    Object *o=malloc(sizeof *o);
    CHECK(o);
    atomic_init(&o->refs,2U);
    o->values[0]=0;
    o->values[1]=0;
    Arg a[2]= {
        {
            o,0
        }, {
            o,1
        }
    };
    pthread_t t[2];
    for(size_t i=0;i<2;i++)P(pthread_create(&t[i],NULL,worker,&a[i]));
    for(size_t i=0;i<2;i++)P(pthread_join(t[i],NULL));
    CHECK(atomic_load(&destroyed)==1U);
    puts("Both writes visible at final release; destroyed once: PASS");
    return 0;
}
