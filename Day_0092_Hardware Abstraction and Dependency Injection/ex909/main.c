#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
static uint32_t get_tick(void *ctx){return *(uint32_t *)ctx;}
int main(void) {
uint32_t now=0;Clock c={get_tick,&now};for(unsigned i=0;i<256;i++){uint32_t start=UINT32_MAX-100U;now=start+i;assert(expired(&c,start,120)==(i>=120));}
puts("256 wrap-safe timeout checks: PASS");
return 0;
}
