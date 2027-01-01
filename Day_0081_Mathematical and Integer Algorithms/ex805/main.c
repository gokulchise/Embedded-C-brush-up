#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <inttypes.h>
#include <stdio.h>
#include <math.h>

static bool rounddiv(int32_t a,int32_t b,int32_t *out){if(b<=0||!out)return false;int32_t q=a/b,r=a%b;int64_t mag=r<0?-(int64_t)r:r;if(2*mag>=b)q+=a<0?-1:1;*out=q;return true;}
int main(void){for(int32_t a=-128;a<=128;a++)for(int32_t b=1;b<=64;b++){int32_t v;assert(rounddiv(a,b,&v));assert(v==(int32_t)round((double)a/b));}int32_t v;assert(rounddiv(INT32_MIN,1,&v)&&v==INT32_MIN);assert(!rounddiv(3,0,&v)&&v==INT32_MIN);puts("16448 rounding pairs; signed limit and rollback: PASS");}
