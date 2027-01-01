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
#define CHANNELS 8U
#define STRIPES 4U
static pthread_mutex_t locks[STRIPES];
static unsigned counts[CHANNELS];
static bool increment(unsigned channel) {
    if(channel>=CHANNELS)return false;
    pthread_mutex_t *m=&locks[channel%STRIPES];
    P(pthread_mutex_lock(m));
    ++counts[channel];
    P(pthread_mutex_unlock(m));
    return true;
}
static void *worker(void *arg) {
    unsigned shift=*(unsigned *)arg;
    for(unsigned i=0;i<8000U;i++)CHECK(increment((i+shift)%CHANNELS));
    return NULL;
}
int main(void) {
    for(size_t i=0;i<STRIPES;i++)P(pthread_mutex_init(&locks[i],NULL));
    pthread_t t[4];
    unsigned ids[4]= {
        0,1,2,3
    };
    for(size_t i=0;i<4;i++)P(pthread_create(&t[i],NULL,worker,&ids[i]));
    for(size_t i=0;i<4;i++)P(pthread_join(t[i],NULL));
    for(size_t i=0;i<CHANNELS;i++)CHECK(counts[i]==4000U);
    CHECK(!increment(CHANNELS));
    for(size_t i=0;i<STRIPES;i++)P(pthread_mutex_destroy(&locks[i]));
    puts("8 channels x 4000 counts; 4 lock stripes PASS");
    return 0;
}
