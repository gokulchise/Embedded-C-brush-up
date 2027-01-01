#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <math.h>

int main(void){for(unsigned h=0;h<1024;++h){Precharge p={0};uint32_t t=UINT32_MAX-3;assert(start(&p,t));State expected=WAIT;for(unsigned i=0;i<10;++i){bool high=(h&(1U<<i))!=0;if(expected==WAIT){if(i==9)expected=FAULT;else if(i&&high&&(h&(1U<<(i-1))))expected=READY;}assert(step(&p,t+i+1,true,high?95U:80U)==expected);}reset(&p);assert(start(&p,t)&&step(&p,t,false,90)==FAULT);}puts("10240 precharge state checks; invalid measurement: PASS");}
