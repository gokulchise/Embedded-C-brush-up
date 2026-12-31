#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <inttypes.h>
#include <string.h>
#include <stdlib.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"FAIL line %d: %s\n",__LINE__,#x); exit(EXIT_FAILURE); } } while (0)
typedef struct { uint64_t next, active_id; bool busy; unsigned result; } Transaction;
static bool start(Transaction *t,uint64_t *id)
{
    if(!t || !id || t->busy || t->next==UINT64_MAX) return false;
    t->active_id=++t->next; t->busy=true; *id=t->active_id; return true;
}
static void cancel(Transaction *t) { t->busy=false; }
static bool complete(Transaction *t,uint64_t id,unsigned value)
{
    if(!t->busy || id!=t->active_id) return false;
    t->result=value; t->busy=false; return true;
}
int main(void)
{
    Transaction t={0}; uint64_t a,b; CHECK(start(&t,&a)); cancel(&t); CHECK(start(&t,&b));
    CHECK(a!=b && !complete(&t,a,999) && t.busy && t.result==0);
    CHECK(complete(&t,b,3500) && t.result==3500); CHECK(!complete(&t,b,777));
    t.next=UINT64_MAX; CHECK(!start(&t,&b));
    printf("Current result=%u; stale and duplicate completions: PASS\n",t.result);
}
