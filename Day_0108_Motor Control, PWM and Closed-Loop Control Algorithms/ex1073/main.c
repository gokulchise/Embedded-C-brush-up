#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <math.h>

int main(void){for(int e=-100;e<=100;++e)for(unsigned k=0;k<=20;++k){int v=e*(int)k;assert(control(e,(uint16_t)k)==(v<0?0:v>1000?1000:v));}assert(control(INT32_MAX,65535)==1000&&control(INT32_MIN,65535)==0);puts("4221 proportional cases; extreme errors: PASS");}
