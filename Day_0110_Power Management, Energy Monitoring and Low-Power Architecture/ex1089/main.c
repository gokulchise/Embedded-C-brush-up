#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <math.h>

int main(void){for(int x=-32;x<=31;++x)for(int y=-32;y<=31;++y){int16_t a[2]={(int16_t)x,(int16_t)y};uint16_t v;assert(rms(a,2,&v)&&v==(uint16_t)sqrt(((double)x*x+(double)y*y)/2));}int16_t a[]={INT16_MIN};uint16_t v;assert(rms(a,1,&v)&&v==32768);puts("4096 RMS pairs; signed minimum: PASS");}
