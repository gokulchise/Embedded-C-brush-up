#include <assert.h>
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>

static unsigned count(uint32_t x){unsigned n=0;while(x){x&=x-1U;++n;}return n;}
int main(void){for(uint32_t x=0;x<65536U;++x){unsigned n=0;for(unsigned i=0;i<32;++i)n+=(unsigned)((x>>i)&1U);assert(count(x)==n);}assert(count(UINT32_MAX)==32);puts("65536 masks and all-ones case passed.");}
