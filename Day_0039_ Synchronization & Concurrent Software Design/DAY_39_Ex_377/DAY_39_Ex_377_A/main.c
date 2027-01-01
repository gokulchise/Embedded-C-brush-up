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
    unsigned balance;
} Account;
static Account accounts[2]= {
    {
        PTHREAD_MUTEX_INITIALIZER,10000U
    }, {
        PTHREAD_MUTEX_INITIALIZER,10000U
    }
};
static bool transfer(unsigned from,unsigned to) {
    if(from>=2U||to>=2U||from==to)return false;
    unsigned first=from<to?from:to,second=from<to?to:from;
    P(pthread_mutex_lock(&accounts[first].m));
    P(pthread_mutex_lock(&accounts[second].m));
    bool ok=accounts[from].balance>0U;
    if(ok) {
        --accounts[from].balance;
        ++accounts[to].balance;
    }
    P(pthread_mutex_unlock(&accounts[second].m));
    P(pthread_mutex_unlock(&accounts[first].m));
    return ok;
}
static void *worker(void *arg) {
    unsigned from=*(unsigned *)arg;
    for(unsigned i=0;i<5000U;i++)CHECK(transfer(from,1U-from));
    return NULL;
}
int main(void) {
    unsigned ids[2]= {
        0,1
    };
    pthread_t t[2];
    for(size_t i=0;i<2;i++)P(pthread_create(&t[i],NULL,worker,&ids[i]));
    for(size_t i=0;i<2;i++)P(pthread_join(t[i],NULL));
    CHECK(accounts[0].balance==10000U&&accounts[1].balance==10000U);
    for(size_t i=0;i<2;i++)P(pthread_mutex_destroy(&accounts[i].m));
    puts("10000 opposing transfers; total=20000; PASS");
    return 0;
}
