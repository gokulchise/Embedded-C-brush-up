#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <math.h>

int main(void){uint16_t prev=1000;for(int t=-40;t<=150;++t){uint16_t v;assert(limit(t,&v)&&v<=prev);assert(v==(t<=60?1000:t>=90?0:(90-t)*1000/30));prev=v;}assert(!limit(151,&prev)&&prev==0);puts("191 thermal limits: PASS");}
