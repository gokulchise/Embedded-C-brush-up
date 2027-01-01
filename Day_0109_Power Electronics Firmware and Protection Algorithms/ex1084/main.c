#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <math.h>

int main(void){for(unsigned a=0;a<=1000;++a)for(unsigned i=0;i<=100;++i){Thermal t={a};assert(step(&t,i));int ref=(int)a+ (i>10?(int)(i*i)-100:i<10?-20:0);if(ref<0)ref=0;if(ref>1000)ref=1000;assert(t.load==(unsigned)ref);}puts("101101 thermal proxy updates: PASS");}
