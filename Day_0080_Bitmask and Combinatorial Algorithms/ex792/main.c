#include <assert.h>
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>

static bool acquire(uint32_t *used,unsigned *out){for(unsigned i=0;i<8;++i){uint32_t bit=UINT32_C(1)<<i;if(!(*used&bit)){*used|=bit;*out=i;return true;}}return false;}
static bool release(uint32_t *used,unsigned i){if(i>=8)return false;uint32_t bit=UINT32_C(1)<<i;if(!(*used&bit))return false;*used&=~bit;return true;}
int main(void){for(uint32_t x=0;x<256;++x){uint32_t m=x;unsigned out=99,i=0;while(i<8&&(x&(UINT32_C(1)<<i)))++i;assert(acquire(&m,&out)==(i<8));if(i<8){assert(out==i);assert(release(&m,i));assert(m==x);}else assert(out==99&&m==x);for(i=0;i<9;++i){m=x;bool ok=i<8&&(x&(UINT32_C(1)<<i));assert(release(&m,i)==ok);if(!ok)assert(m==x);}}puts("256 allocation and 2304 release cases passed.");}
