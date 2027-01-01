#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <inttypes.h>
#include <stdio.h>
#include <math.h>

static bool step(double *y,double x,double alpha){if(!y||!isfinite(*y)||fabs(*y)>1e6||!isfinite(x)||fabs(x)>1e6||!isfinite(alpha)||alpha<=0||alpha>1)return false;*y+=alpha*(x-*y);return true;}
int main(void){for(unsigned a=1;a<=10;a++){double y=0,k=(double)a/10;for(unsigned i=1;i<=100;i++){assert(step(&y,100,k));assert(fabs(y-100*(1-pow(1-k,i)))<1e-10);}}double y=0;assert(!step(&y,1,0)&&y==0);assert(!step(&y,NAN,.5)&&y==0);for(unsigned i=0;i<10;i++)assert(step(&y,100,.25));printf("10 samples: %.6f; 1000 response checks: PASS\n",y);}
