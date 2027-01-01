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
    uint32_t version;
    unsigned low,high;
} Snapshot;
static pthread_mutex_t m=PTHREAD_MUTEX_INITIALIZER;
static Snapshot s= {
    0,10,20
};
static Snapshot read_state(void) {
    P(pthread_mutex_lock(&m));
    Snapshot v=s;
    P(pthread_mutex_unlock(&m));
    return v;
}
static bool commit(uint32_t expected,unsigned low,unsigned high) {
    P(pthread_mutex_lock(&m));
    bool ok=s.version==expected&&s.version<UINT32_MAX&&low<=high;
    if(ok)s=(Snapshot) {
        s.version+1U,low,high
    };
    P(pthread_mutex_unlock(&m));
    return ok;
}
static void *worker(void *arg) {
    (void)arg;
    for(unsigned i=0;i<5000U;i++) {
        for(;;) {
            Snapshot v=read_state();
            CHECK(v.low<=v.high);
            if(commit(v.version,v.low+1U,v.high+1U))break;
        }
    }
    return NULL;
}
int main(void) {
    Snapshot old=read_state();
    CHECK(commit(old.version,11,21));
    CHECK(!commit(old.version,1,2));
    CHECK(!commit(1,99,0));
    pthread_t a,b;
    P(pthread_create(&a,NULL,worker,NULL));
    P(pthread_create(&b,NULL,worker,NULL));
    P(pthread_join(a,NULL));
    P(pthread_join(b,NULL));
    Snapshot v=read_state();
    CHECK(v.version==10001U&&v.low==10011U&&v.high==10021U);
    P(pthread_mutex_destroy(&m));
    puts("Version=10001; stale commit rejected; coherent snapshots PASS");
    return 0;
}
