#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdatomic.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"FAIL %s:%d %s\n",__FILE__,__LINE__,#x); exit(EXIT_FAILURE); } } while(0)
#define CAP 8U
typedef enum
{
    IDLE, ACTIVE, STOPPING
}
State;
typedef struct
{
    State state;
    uint32_t gen;
    size_t requested, len;
    uint8_t stage[CAP], published[CAP];
}
Rx;
static bool start(Rx *r, size_t n, uint32_t *token)
{
    if(!r||!token||r->state!=IDLE||!n||n>CAP||r->gen==UINT32_MAX)return false;
    r->requested=n;
    r->state=ACTIVE;
    *token=++r->gen;
    return true;
}
static bool finish(Rx *r, uint32_t token, size_t residual, bool ok, bool quiet)
{
    if(!r||r->state!=ACTIVE||r->gen!=token||!quiet)return false;
    r->state=IDLE;
    if(!ok||residual>=r->requested)return false;
    size_t n=r->requested-residual;
    memcpy(r->published, r->stage, n);
    r->len=n;
    return true;
}
static bool cancel(Rx *r)
{
    if(!r||r->state!=ACTIVE)return false;
    r->state=STOPPING;
    return true;
}
static bool stopped(Rx *r, uint32_t token, bool quiet)
{
    if(!r||r->state!=STOPPING||token!=r->gen||!quiet)return false;
    r->state=IDLE;
    return true;
}
int main(void)
{
    Rx r=
    {
        0
    };
    uint32_t a, b;
    CHECK(start(&r, 4, &a));
    memcpy(r.stage, "ABCD", 4);
    CHECK(finish(&r, a, 1, true, true));
    CHECK(r.len==3&&memcmp(r.published, "ABC", 3)==0);
    CHECK(start(&r, 4, &b));
    memcpy(r.stage, "WXYZ", 4);
    CHECK(!finish(&r, a, 0, true, true)&&r.state==ACTIVE);
    CHECK(!finish(&r, b, 0, true, false)&&r.state==ACTIVE);
    CHECK(!finish(&r, b, 5, true, true)&&r.state==IDLE);
    CHECK(r.len==3&&memcmp(r.published, "ABC", 3)==0);
    CHECK(start(&r, 4, &b)&&cancel(&r));
    CHECK(!start(&r, 4, &a)&&!stopped(&r, b, false));
    CHECK(!finish(&r, b, 0, true, true));
    CHECK(stopped(&r, b, true));
    CHECK(start(&r, 4, &b));
    memcpy(r.stage, "FAIL", 4);
    CHECK(!finish(&r, b, 0, false, true));
    CHECK(r.len==3&&memcmp(r.published, "ABC", 3)==0);
    CHECK(start(&r, 4, &b));
    memcpy(r.stage, "DATA", 4);
    CHECK(finish(&r, b, 0, true, true)&&r.len==4);
    CHECK(memcmp(r.published, "DATA", 4)==0);
    printf("Published=%.*s; partial RX, stale token, invalid residual, cancellation and rollback: PASS\n", (int)r.len, (char*)r.published);
}
