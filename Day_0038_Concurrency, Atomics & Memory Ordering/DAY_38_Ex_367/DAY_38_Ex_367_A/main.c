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
static atomic_uint shared = ATOMIC_VAR_INIT(10U);
int main(void) {
    atomic_uint local;
    atomic_init(&local,20U);
    CHECK(atomic_load(&shared)==10U);
    CHECK(atomic_exchange(&local,30U)==20U);
    atomic_store(&shared,42U);
    CHECK(atomic_load(&shared)==42U && atomic_load(&local)==30U);
    printf("Atomic unsigned lock-free: %s; values 42,30; PASS\n",atomic_is_lock_free(&local)?"yes":"no");
    return 0;
}
