#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <inttypes.h>
#include <stdio.h>
#include <math.h>

static bool powmod(uint32_t a,uint32_t e,uint32_t m,uint32_t *out){if(!m||!out)return false;uint64_t x=a%m,r=1U%m;while(e){if(e&1U)r=r*x%m;x=x*x%m;e>>=1;}*out=(uint32_t)r;return true;}
int main(void){unsigned n=0;for(uint32_t m=1;m<=32;m++)for(uint32_t a=0;a<32;a++)for(uint32_t e=0;e<16;e++){uint32_t r=1U%m,v=0;for(uint32_t j=0;j<e;j++)r=(r*a)%m;assert(powmod(a,e,m,&v)&&v==r);n++;}uint32_t v=9;assert(!powmod(2,3,0,&v)&&v==9);assert(powmod(UINT32_MAX-1,2,UINT32_MAX,&v)&&v==1);printf("%u modular powers; invalid modulus: PASS\n",n);}
