#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <inttypes.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"%s:%d: FAIL: %s\n",__FILE__,__LINE__,#x); exit(EXIT_FAILURE); } } while (0)

typedef struct{unsigned live,log[4],released;} Ledger;
static bool acquire(Ledger *l,unsigned i,int fail){if((int)i==fail)return false;CHECK(!(l->live&(1U<<i)));l->live|=1U<<i;return true;}
static void release(Ledger *l,unsigned i){CHECK(l->live&(1U<<i));l->live&=~(1U<<i);CHECK(l->released<4);l->log[l->released++]=i;}
static bool run(Ledger *l,int fail){unsigned n=0;while(n<4&&acquire(l,n,fail))++n;bool ok=n==4;while(n)release(l,--n);return ok;}
int main(void){for(int fail=-1;fail<4;++fail){Ledger l={0};CHECK(run(&l,fail)==(fail<0));unsigned count=fail<0?4U:(unsigned)fail;CHECK(!l.live&&l.released==count);for(unsigned j=0;j<count;++j)CHECK(l.log[j]==count-j-1U);printf("Failure stage %d: released=%u live=%u\n",fail,l.released,l.live);}puts("All resource-ledger schedules: PASS");}
