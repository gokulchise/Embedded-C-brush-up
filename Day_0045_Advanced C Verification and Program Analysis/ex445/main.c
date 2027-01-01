#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <inttypes.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"%s:%d: FAIL: %s\n",__FILE__,__LINE__,#x); exit(EXIT_FAILURE); } } while (0)

static bool calc(int32_t a,int32_t b,unsigned op,int32_t *out){if(!out||op>2)return false;int64_t x=a,y=b;int64_t v=op==0?x+y:op==1?x-y:x*y;if(v<INT32_MIN||v>INT32_MAX)return false;*out=(int32_t)v;return true;}
int main(void){int32_t a[]={INT32_MIN,INT32_MIN+1,-65536,-1,0,1,65536,INT32_MAX-1,INT32_MAX};unsigned cases=0;for(size_t i=0;i<sizeof a/sizeof *a;++i)for(size_t j=0;j<sizeof a/sizeof *a;++j){int64_t x=a[i],y=a[j],r[]={x+y,x-y,x*y};for(unsigned op=0;op<3;++op){int32_t out=123;bool valid=r[op]>=INT32_MIN&&r[op]<=INT32_MAX;CHECK(calc(a[i],a[j],op,&out)==valid);CHECK(valid?(int64_t)out==r[op]:out==123);++cases;}}printf("%u arithmetic boundary cases: PASS\n",cases);
#ifdef INJECT_UB
 volatile int32_t x=INT32_MAX; volatile int32_t y=1; volatile int32_t z=x+y; printf("%" PRId32 "\n",z);
#endif
}
