#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>

int main(void){for(unsigned h=0;h<256;++h){Detector d={0};unsigned run=0,last=2;for(unsigned i=0;i<8;++i){unsigned x=(h>>i)&1U;run=x==last?run+1:1;last=x;assert(feed(&d,(uint16_t)x));assert(d.stuck==(run>=4));}}puts("2048 stuck-value state checks: PASS");}
