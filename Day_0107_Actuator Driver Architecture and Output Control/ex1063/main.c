#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <math.h>

int main(void){for(uint32_t t=0;t<256;++t){Guard g={0};uint32_t now=UINT32_MAX-t;assert(step(&g,true,now));assert(step(&g,true,now+9));assert(!step(&g,true,now+10)&&g.locked);assert(!reset(&g,true));assert(!step(&g,false,now+11));assert(reset(&g,false));assert(step(&g,true,now+12));}puts("256 on-time and rollover scenarios: PASS");}
