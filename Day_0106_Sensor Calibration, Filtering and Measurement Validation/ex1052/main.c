#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>

int main(void){Filter f={0};uint16_t v;assert(feed(&f,0,&v)&&v==0);double ref=0;for(unsigned i=0;i<128;++i){uint16_t x=(uint16_t)(i<64?4095:0);ref+=(x-ref)/4;assert(feed(&f,x,&v));assert(fabs((double)v-ref)<0.52);}assert(!feed(&f,5000,&v));puts("128 fixed-point response checks: PASS");}
