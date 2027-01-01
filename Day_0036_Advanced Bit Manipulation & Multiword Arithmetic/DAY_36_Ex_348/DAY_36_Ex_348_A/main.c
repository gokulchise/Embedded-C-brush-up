#include <stdint.h>
#include <inttypes.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <string.h>
#include <math.h>
#include <float.h>
#include <fenv.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"FAIL line %d: %s\n",__LINE__,#x); exit(EXIT_FAILURE); } } while (0)

static bool extend(uint32_t u,unsigned w,int32_t *out){
    if(!out||w==0U||w>32U)return false;
    uint64_t mod=UINT64_C(1)<<w;
    if((uint64_t)u>=mod)return false;
    int64_t v=(int64_t)u;
    if((uint64_t)u>=mod/2U)v-=(int64_t)mod;
    *out=(int32_t)v;return true;
}
int main(void){int32_t v=0;for(unsigned w=1;w<=16U;++w){uint32_t n=UINT32_C(1)<<w;for(uint32_t u=0;u<n;++u){CHECK(extend(u,w,&v));CHECK(v==((u<n/2U)?(int32_t)u:(int32_t)u-(int32_t)n));}} CHECK(extend(0x80000000U,32,&v)&&v==INT32_MIN);CHECK(extend(0xFBU,8,&v)&&v==-5);CHECK(!extend(256,8,&v)&&v==-5);printf("0xFB (8 bits) = %" PRId32 "; sign extension PASS\n",v);}
