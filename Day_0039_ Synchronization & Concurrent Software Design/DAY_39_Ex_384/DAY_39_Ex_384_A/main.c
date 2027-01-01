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
typedef void (*Callback)(void *);
static pthread_mutex_t m=PTHREAD_MUTEX_INITIALIZER;
static Callback fn;
static void *ctx;
static unsigned in_flight;
static bool register_cb(Callback f,void *c) {
    P(pthread_mutex_lock(&m));
    bool ok=f!=NULL&&fn==NULL&&in_flight==0U;
    if(ok) {
        fn=f;
        ctx=c;
    }
    P(pthread_mutex_unlock(&m));
    return ok;
}
static bool unregister_cb(void) {
    P(pthread_mutex_lock(&m));
    bool ok=fn!=NULL&&in_flight==0U;
    if(ok) {
        fn=NULL;
        ctx=NULL;
    }
    P(pthread_mutex_unlock(&m));
    return ok;
}
static bool dispatch(void) {
    P(pthread_mutex_lock(&m));
    Callback f=fn;
    void *c=ctx;
    bool ok=f!=NULL&&in_flight<UINT_MAX;
    if(ok)++in_flight;
    P(pthread_mutex_unlock(&m));
    if(!ok)return false;
    f(c);
    P(pthread_mutex_lock(&m));
    --in_flight;
    P(pthread_mutex_unlock(&m));
    return true;
}
static void cb(void *arg) {
    unsigned *n=arg;
    CHECK(!unregister_cb());
    ++*n;
}
static void *worker(void *arg) {
    (void)arg;
    CHECK(dispatch());
    return NULL;
}
int main(void) {
    unsigned n=0;
    CHECK(register_cb(cb,&n));
    CHECK(!register_cb(cb,&n));
    pthread_t t;
    P(pthread_create(&t,NULL,worker,NULL));
    P(pthread_join(t,NULL));
    CHECK(n==1U&&unregister_cb()&&!dispatch());
    P(pthread_mutex_destroy(&m));
    puts("Callback outside lock; active unregister rejected; PASS");
    return 0;
}
