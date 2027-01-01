#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <inttypes.h>
#include <stdio.h>
#include <math.h>

static bool simpson(unsigned n,double *out){if(!out||!n||n%2||n>4096)return false;double h=1.0/n,s=1;for(unsigned i=1;i<n;i++){double x=i*h;s+=(i%2?4.0:2.0)*x*x*x*x;}*out=s*h/3;return true;}
int main(void){for(unsigned n=2;n<=1024;n*=2){double v;assert(simpson(n,&v));assert(fabs((v-.2)-2.0/(15.0*n*n*n*n))<1e-12);}double v=9;assert(!simpson(3,&v)&&v==9);assert(simpson(128,&v));printf("Integral=%.10f; 10 resolutions: PASS\n",v);}
