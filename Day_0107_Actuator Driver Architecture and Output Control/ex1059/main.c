#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <math.h>

int main(void){for(uint32_t d=1;d<=100;++d){Pulse p={0};uint32_t t=UINT32_MAX-20;assert(start(&p,t,d));assert(!start(&p,t,1));assert(step(&p,t+d-1));assert(!step(&p,t+d));assert(!step(&p,t+d+1));}puts("100 pulse durations across rollover: PASS");}
