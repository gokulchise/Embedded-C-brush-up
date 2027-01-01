#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <math.h>
#include <string.h>

static void cov(const double x[4],const double y[4],double out[4])
{
    double mx=0,my=0;for(size_t i=0;i<4;++i){mx+=x[i];my+=y[i];}mx/=4;my/=4;
    double xx=0,xy=0,yy=0;for(size_t i=0;i<4;++i){double a=x[i]-mx,b=y[i]-my;xx+=a*a;xy+=a*b;yy+=b*b;}
    out[0]=xx/3;out[1]=out[2]=xy/3;out[3]=yy/3;
}
int main(void)
{
    double x[4]={1,2,3,4},y[4]={2,4,6,8},o[4];cov(x,y,o);
    assert(fabs(o[0]-5.0/3)<1e-12&&fabs(o[1]-10.0/3)<1e-12&&o[1]==o[2]&&fabs(o[3]-20.0/3)<1e-12);
    printf("Covariance: %.6f %.6f %.6f %.6f: PASS\n",o[0],o[1],o[2],o[3]);return 0;
}
