#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <math.h>
#include <string.h>

static void rotate(double x,double y,double theta,double out[2])
{
    double c=cos(theta),s=sin(theta); out[0]=c*x-s*y;out[1]=s*x+c*y;
}
int main(void)
{
    double o[2]; unsigned cases=0;
    for(int t=0;t<=360;++t){rotate(3,4,(double)t*acos(-1.0)/180.0,o);assert(fabs(hypot(o[0],o[1])-5)<1e-12);++cases;}
    rotate(3,4,acos(-1.0)/2,o);assert(fabs(o[0]+4)<1e-12&&fabs(o[1]-3)<1e-12);
    printf("90 deg: (-4,3); %u norm checks: PASS\n",cases);return 0;
}
