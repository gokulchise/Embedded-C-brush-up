#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <math.h>
#include <string.h>

enum {N=32};
static double power(const double x[N],size_t k)
{
    double c=2*cos(2*acos(-1.0)*(double)k/N),s1=0,s2=0;
    for(size_t n=0;n<N;++n){double s=x[n]+c*s1-s2;s2=s1;s1=s;}
    return s1*s1+s2*s2-c*s1*s2;
}
int main(void)
{
    double x[N];unsigned cases=0;
    for(size_t tone=1;tone<=8;++tone){for(size_t n=0;n<N;++n)x[n]=cos(2*acos(-1.0)*(double)tone*(double)n/N)+0.25;
        for(size_t k=0;k<=N/2;++k){double r=0,j=0;for(size_t n=0;n<N;++n){double t=2*acos(-1.0)*(double)k*(double)n/N;r+=x[n]*cos(t);j-=x[n]*sin(t);}assert(fabs(power(x,k)-(r*r+j*j))<1e-8);++cases;}}
    printf("%u Goertzel/DFT power comparisons: PASS\n",cases);return 0;
}
