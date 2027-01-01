#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <inttypes.h>
#include <stdio.h>
#include <math.h>

static bool ceildiv(uint32_t a,uint32_t b,uint32_t *out){if(!b||!out)return false;*out=a/b+(uint32_t)(a%b!=0);return true;}
int main(void){for(uint32_t a=0;a<256;a++)for(uint32_t b=1;b<=256;b++){uint32_t v;assert(ceildiv(a,b,&v)&&v==(a+b-1)/b);}uint32_t v;assert(ceildiv(UINT32_MAX,2,&v)&&v==UINT32_C(2147483648));assert(!ceildiv(2,0,&v)&&v==UINT32_C(2147483648));puts("65536 division pairs; UINT32_MAX and rollback: PASS");}
