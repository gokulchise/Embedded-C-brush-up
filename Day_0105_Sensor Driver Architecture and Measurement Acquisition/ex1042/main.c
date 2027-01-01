#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>

static bool rd(void *ctx,unsigned i,uint16_t *v){unsigned mask=*(unsigned*)ctx;*v=(uint16_t)(100+i);return !(mask&(1U<<i));}
int main(void){for(unsigned m=0;m<16;++m){Scan s={{9,9,9,9}};assert(scan(rd,&m,&s)==(!m));for(unsigned i=0;i<4;++i)assert(s.raw[i]==(m?9:100+i));}puts("16 scan failure masks: PASS");}
