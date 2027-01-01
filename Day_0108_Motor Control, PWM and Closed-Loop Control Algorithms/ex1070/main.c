#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <math.h>

int main(void){const uint8_t expected[]={5,6,10,9};for(unsigned h=0;h<256;++h){unsigned p=0;int ref=0;for(unsigned i=0;i<8;++i){bool forward=(h&(1U<<i))!=0;ref=(ref+(forward?1:3))%4;uint8_t v;assert(advance(&p,forward,&v)&&p==(unsigned)ref&&v==expected[ref]);}}puts("2048 stepper phase transitions: PASS");}
