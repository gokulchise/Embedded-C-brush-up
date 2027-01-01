#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <math.h>

int main(void){for(unsigned mask=0;mask<4;++mask)for(unsigned v=0;v<=500;++v){Bus b={(mask&1U)!=0,(mask&2U)!=0};sample(&b,v);assert(b.uv==(v<=280||(v<300&&(mask&1U))));assert(b.ov==(v>=420||(v>400&&(mask&2U))));}puts("2004 voltage alarm cases: PASS");}
