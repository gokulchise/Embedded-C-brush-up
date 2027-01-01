#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <inttypes.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"FAIL %s:%d: %s\n",__FILE__,__LINE__,#x); exit(EXIT_FAILURE); } } while (0)
typedef struct { unsigned bad,good;bool degraded;} Health;
static void sample(Health *h,bool ok){if(ok){h->bad=0;if(h->good<2)++h->good;if(h->good==2)h->degraded=false;}else{h->good=0;if(h->bad<3)++h->bad;if(h->bad==3)h->degraded=true;}}
int main(void){Health h={0};sample(&h,false);sample(&h,false);sample(&h,true);CHECK(!h.degraded);for(unsigned i=0;i<3;++i)sample(&h,false);CHECK(h.degraded);sample(&h,true);CHECK(h.degraded);sample(&h,true);CHECK(!h.degraded);puts("Three failures, interrupted streak, two successes: PASS");}
