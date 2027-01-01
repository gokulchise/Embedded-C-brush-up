#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <math.h>

int main(void){PID p={0};uint16_t v;assert(step(&p,100,100,&v)&&v==0);assert(step(&p,150,100,&v)&&v==150);assert(step(&p,150,120,&v)&&v==120);assert(!step(&p,1001,0,&v)&&v==120&&p.prev==120);for(unsigned i=0;i<100;++i)assert(step(&p,1000,0,&v)&&v==1000&&p.integral==80);puts("Setpoint change, derivative response, saturation and rollback: PASS");}
