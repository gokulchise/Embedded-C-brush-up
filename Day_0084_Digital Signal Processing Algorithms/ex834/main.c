#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <math.h>
#include <string.h>

enum {N=16};
static void dft(const double x[N],double re[N],double im[N])
{
    for(size_t k=0;k<N;++k){double r=0,j=0;for(size_t n=0;n<N;++n){double t=2*acos(-1.0)*(double)k*(double)n/N;r+=x[n]*cos(t);j-=x[n]*sin(t);}re[k]=r;im[k]=j;}
}
int main(void)
{
    double x[N],r[N],j[N];unsigned cases=0;
    for(size_t tone=1;tone<N/2;++tone){for(size_t n=0;n<N;++n)x[n]=cos(2*acos(-1.0)*(double)tone*(double)n/N);dft(x,r,j);for(size_t k=0;k<N;++k){double e=(k==tone||k==N-tone)?8:0;assert(fabs(r[k]-e)<1e-10&&fabs(j[k])<1e-10);++cases;}}
    printf("%u DFT bin comparisons: PASS\n",cases);return 0;
}
