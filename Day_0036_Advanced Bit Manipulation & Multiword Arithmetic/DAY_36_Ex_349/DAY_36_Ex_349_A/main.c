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

static bool asr(int32_t x,unsigned n,int32_t *out){if(!out||n>=32U)return false;int64_t d=INT64_C(1)<<n;int64_t q=(int64_t)x/d;if(x<0 && (int64_t)x%d!=0)--q;*out=(int32_t)q;return true;}
int main(void){int32_t v;CHECK(asr(-5,1,&v)&&v==-3);printf("-5 arithmetic >> 1 = %" PRId32 "\n",v);for(unsigned n=0;n<32U;++n){CHECK(asr(INT32_MIN,n,&v)&&v==INT32_MIN/(INT64_C(1)<<n));CHECK(asr(-1,n,&v)&&v==-1);CHECK(asr(INT32_MAX,n,&v)&&v==(int32_t)((uint32_t)INT32_MAX>>n));}CHECK(!asr(1,32,&v));puts("Shift boundaries PASS");}
