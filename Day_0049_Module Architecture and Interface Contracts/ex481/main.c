#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"FAIL %s:%d: %s\n",__FILE__,__LINE__,#x); exit(EXIT_FAILURE); } } while(0)
typedef uint32_t (*Now)(void *);
typedef struct {Now now;void *ctx;uint32_t stamp;bool valid;} Cache;
static bool fresh(const Cache *c){return c&&c->now&&c->valid&&(uint32_t)(c->now(c->ctx)-c->stamp)<100U;}
static uint32_t fake(void *p){return *(uint32_t *)p;}
int main(void){uint32_t tick=UINT32_MAX-49U;Cache c={fake,&tick,tick,true};CHECK(fresh(&c));tick+=99U;CHECK(fresh(&c));++tick;CHECK(!fresh(&c));c.valid=false;CHECK(!fresh(&c));puts("Injected clock: 99 ms fresh, 100 ms stale across wrap: PASS");}
