#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <math.h>

int main(void){for(uint32_t p=0;p<=100;++p)for(uint32_t ms=1;ms<=100;++ms){uint32_t v;assert(rpm(p,20,ms,&v));assert(v==(uint32_t)lround((double)p*3000/ms));}uint32_t v=77;assert(!rpm(UINT32_MAX,1,1,&v)&&v==77);assert(!rpm(1,0,1,&v)&&v==77);puts("10100 RPM conversions; overflow rollback: PASS");}
