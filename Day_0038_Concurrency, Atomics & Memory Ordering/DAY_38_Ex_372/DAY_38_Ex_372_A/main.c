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
static pthread_mutex_t lock=PTHREAD_MUTEX_INITIALIZER;
static unsigned count,sum;
static void *writer(void *arg) {
    (void)arg;
    for(unsigned i=0;i<5000U;i++) {
        P(pthread_mutex_lock(&lock));
        ++count;
        sum+=3U;
        P(pthread_mutex_unlock(&lock));
    }
    return NULL;
}
static void *reader(void *arg) {
    (void)arg;
    for(unsigned i=0;i<5000U;i++) {
        P(pthread_mutex_lock(&lock));
        CHECK(sum==3U*count);
        P(pthread_mutex_unlock(&lock));
    }
    return NULL;
}
int main(void) {
    pthread_t a,b,c;
    P(pthread_create(&a,NULL,writer,NULL));
    P(pthread_create(&b,NULL,writer,NULL));
    P(pthread_create(&c,NULL,reader,NULL));
    P(pthread_join(a,NULL));
    P(pthread_join(b,NULL));
    P(pthread_join(c,NULL));
    CHECK(count==10000U&&sum==30000U);
    P(pthread_mutex_destroy(&lock));
    puts("Count=10000 sum=30000; invariant PASS");
    return 0;
}
