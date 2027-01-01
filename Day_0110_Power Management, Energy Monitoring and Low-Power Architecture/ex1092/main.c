#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <math.h>

int main(void){for(uint32_t c=1;c<=100;++c)for(uint32_t u=0;u<=200;++u){unsigned v;assert(soc(c,u,&v));assert(v==(u>=c?0U:(unsigned)lround((double)(c-u)*100/c)));}puts("20100 remaining capacity estimates: PASS");}
