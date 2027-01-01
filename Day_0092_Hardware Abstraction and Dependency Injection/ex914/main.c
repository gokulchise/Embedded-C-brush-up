#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
static uint32_t get_tick(void *ctx){return *(uint32_t *)ctx;}
static void write_reg(void *ctx,uint32_t v){*(uint32_t *)ctx=v;}
int main(void) {
for(unsigned a=0;a<16;a++)for(unsigned b=0;b<16;b++)for(unsigned c=0;c<16;c++){uint32_t v=a;Reg r={get_tick,write_reg,&v};modify(&r,b,c);assert(v==((a&~b)|(c&b)));}
puts("4096 masked register updates: PASS");
return 0;
}
