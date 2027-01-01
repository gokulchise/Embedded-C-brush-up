#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <inttypes.h>
#include <stdio.h>
#include <math.h>

typedef struct{uint32_t num,den;} Ratio;
static uint32_t gcd(uint32_t a,uint32_t b){while(b){uint32_t t=a%b;a=b;b=t;}return a;}
static bool reduce(uint32_t a,uint32_t b,Ratio *out){if(!b||!out)return false;uint32_t g=gcd(a,b);*out=(Ratio){a/g,b/g};return true;}
int main(void){for(uint32_t a=0;a<=128;a++)for(uint32_t b=1;b<=128;b++){Ratio r;assert(reduce(a,b,&r));assert((uint64_t)r.num*b==(uint64_t)r.den*a&&gcd(r.num,r.den)==1);}Ratio r={9,7};assert(!reduce(1,0,&r)&&r.num==9&&r.den==7);assert(reduce(84000000,1000000,&r));printf("16512 ratios; example=%" PRIu32 "/%" PRIu32 ": PASS\n",r.num,r.den);}
