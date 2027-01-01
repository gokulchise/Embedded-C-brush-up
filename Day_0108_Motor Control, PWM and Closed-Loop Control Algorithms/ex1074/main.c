#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <math.h>

int main(void){PI p={0,2,1};uint16_t v;for(unsigned i=0;i<100;++i){assert(step(&p,1000,&v)&&v==1000&&p.integral==0);}assert(step(&p,100,&v)&&v==300&&p.integral==100);assert(step(&p,0,&v)&&v==100);assert(step(&p,-50,&v)&&v==0&&p.integral==100);assert(!step(&p,1001,&v)&&v==0);puts("100 saturated steps; integration and invalid input: PASS");}
