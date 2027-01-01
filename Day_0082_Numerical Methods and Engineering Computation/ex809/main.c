#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <inttypes.h>
#include <stdio.h>
#include <math.h>

static bool trap(unsigned n,double *out){if(!out||!n||n>4096)return false;double h=1.0/n,s=.5;for(unsigned i=1;i<n;i++){double x=i*h;s+=x*x;}*out=s*h;return true;}
int main(void){double prev=1;for(unsigned n=1;n<=1024;n*=2){double v;assert(trap(n,&v));double e=v-1.0/3;assert(fabs(e-1.0/(6.0*n*n))<1e-12&&e<prev);prev=e;}double v=3;assert(!trap(0,&v)&&v==3);assert(trap(128,&v));printf("Integral=%.10f; 11 resolutions; rollback: PASS\n",v);}
