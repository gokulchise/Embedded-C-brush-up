#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <inttypes.h>
#include <stdio.h>
#include <math.h>

static bool slope(double x,double h,double *out){if(!out||!isfinite(x)||!isfinite(h)||fabs(x)>10||h<1e-6||h>.1)return false;*out=(sin(x+h)-sin(x-h))/(2*h);return true;}
int main(void){for(int i=-100;i<=100;i++){double x=(double)i/10,v;assert(slope(x,.001,&v)&&fabs(v-cos(x))<2e-7);}double v=42;assert(!slope(1,0,&v)&&v==42);assert(slope(0,.001,&v));printf("Slope at zero=%.9f; 201 samples: PASS\n",v);}
