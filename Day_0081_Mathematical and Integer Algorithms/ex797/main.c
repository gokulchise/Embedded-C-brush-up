#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <inttypes.h>
#include <stdio.h>
#include <math.h>

static uint32_t gcd(uint32_t a,uint32_t b){while(b){uint32_t r=a%b;a=b;b=r;}return a;}
static bool lcm(uint32_t a,uint32_t b,uint32_t *out){if(!out)return false;if(!a||!b){*out=0;return true;}uint32_t q=a/gcd(a,b);if(q>UINT32_MAX/b)return false;*out=q*b;return true;}
int main(void){unsigned cases=0;for(uint32_t a=1;a<=64;a++)for(uint32_t b=1;b<=64;b++){uint32_t g=1;for(uint32_t k=1;k<=a&&k<=b;k++)if(a%k==0&&b%k==0)g=k;assert(gcd(a,b)==g);uint32_t v=0;assert(lcm(a,b,&v)&&v==a*b/g);cases++;}uint32_t v=77;assert(!lcm(UINT32_MAX,2,&v)&&v==77);assert(lcm(0,0,&v)&&v==0);printf("%u GCD/LCM pairs; overflow rollback: PASS\n",cases);}
