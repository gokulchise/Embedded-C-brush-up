#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <inttypes.h>
#include <stdio.h>
#include <math.h>

static bool mul(uint32_t a,uint32_t b,uint32_t *r){if(b&&a>UINT32_MAX/b)return false;*r=a*b;return true;}
static bool power(uint32_t a,uint32_t e,uint32_t *out){if(!out)return false;uint32_t r=1;while(e){if((e&1U)&&!mul(r,a,&r))return false;e>>=1;if(e&&!mul(a,a,&a))return false;}*out=r;return true;}
int main(void){for(uint32_t a=0;a<=32;a++)for(uint32_t e=0;e<=32;e++){uint64_t r=1;bool ok=true;for(uint32_t j=0;j<e;j++){r*=a;if(r>UINT32_MAX){ok=false;break;}}uint32_t v=99;assert(power(a,e,&v)==ok);if(ok)assert(v==r);else assert(v==99);}uint32_t v=0;assert(power(UINT32_MAX,1,&v)&&v==UINT32_MAX);puts("1089 powers; overflow rollback: PASS");}
