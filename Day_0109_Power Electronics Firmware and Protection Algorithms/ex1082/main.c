#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <math.h>

int main(void){for(uint32_t mhz=1;mhz<=200;++mhz)for(uint32_t ns=0;ns<=1000;ns+=10){uint32_t v;assert(counts(mhz*1000000U,ns,&v));assert(v==(mhz*ns+999U)/1000U);}puts("20200 ceiling timing conversions: PASS");}
