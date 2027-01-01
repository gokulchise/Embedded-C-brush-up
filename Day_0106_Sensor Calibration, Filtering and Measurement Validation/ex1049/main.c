#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>

int main(void){Table t={{0,1000,2000,4095},{0,500,1500,3595}},s;assert(configure(&s,&t));for(unsigned i=0;i<4096;++i){uint16_t v;assert(convert(&s,(uint16_t)i,&v));assert(v==(i<=1000?(i+1)/2:i-500));}t.x[2]=1000;assert(!configure(&s,&t)&&s.x[2]==2000);puts("4096 piecewise conversions: PASS");}
