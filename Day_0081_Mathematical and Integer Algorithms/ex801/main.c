#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <inttypes.h>
#include <stdio.h>
#include <math.h>

static uint32_t isqrt(uint32_t n){uint32_t lo=0,hi=65536;while(hi-lo>1){uint32_t m=lo+(hi-lo)/2;if(m<=n/m)lo=m;else hi=m;}return lo;}
static void check(uint32_t n){uint64_t r=isqrt(n);assert(r*r<=n&&(r+1)*(r+1)>n);}
int main(void){for(uint32_t n=0;n<=65535;n++)check(n);for(uint32_t k=1;k<=65535;k++){uint32_t s=k*k;check(s-1);check(s);check(s+1);}check(UINT32_MAX);printf("262142 square-root checks; max root=%" PRIu32 ": PASS\n",isqrt(UINT32_MAX));}
