#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <inttypes.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"FAIL %s:%d: %s\n",__FILE__,__LINE__,#x); exit(EXIT_FAILURE); } } while (0)
typedef struct { uint32_t revision, period; } Config;
static bool commit(Config *c,uint32_t expected,uint32_t period) {
    if(!c || c->revision!=expected || expected==UINT32_MAX || period<10 || period>1000) return false;
    *c=(Config){expected+1U,period}; return true;
}
int main(void){Config c={1,100}; CHECK(commit(&c,1,200)); CHECK(!commit(&c,1,300)&&c.period==200); CHECK(!commit(&c,2,0)); CHECK(c.revision==2); c.revision=UINT32_MAX; CHECK(!commit(&c,UINT32_MAX,100)); puts("Revision conflict, range and exhaustion: PASS");}
