#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <inttypes.h>
#include <stdio.h>
#include <math.h>

static double f(double x){return x*x-2;}
static bool bisect(double l,double r,double *out){if(!out||!isfinite(l)||!isfinite(r)||l<0||r>10||l>r||f(l)>0||f(r)<0)return false;for(unsigned i=0;i<48;i++){double m=l+(r-l)/2;if(f(m)<0)l=m;else r=m;}*out=l+(r-l)/2;return true;}
int main(void){for(unsigned i=0;i<100;i++){double x;assert(bisect((double)i/100,2+(double)i/100,&x)&&fabs(x-sqrt(2))<1e-12);}double x=7;assert(!bisect(2,3,&x)&&x==7);assert(bisect(0,2,&x));printf("Root=%.12f; 100 brackets; rollback: PASS\n",x);}
