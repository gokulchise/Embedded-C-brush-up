#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <inttypes.h>
#include <stdio.h>
#include <math.h>

static bool root(double a,double *out){if(!out||!isfinite(a)||a<0||a>10000)return false;if(a==0){*out=0;return true;}/* Small positives are excluded for this bounded teaching solver. */if(a<1e-6)return false;double x=a>=1?a:1;for(unsigned i=0;i<40;i++)x=(x+a/x)/2;*out=x;return true;}
int main(void){for(unsigned i=0;i<=10000;i++){double a=(double)i/10,x;assert(root(a,&x)&&fabs(x-sqrt(a))<1e-10);}double x;assert(root(1e-6,&x)&&fabs(x-.001)<1e-12);assert(!root(-1,&x)&&fabs(x-.001)<1e-12);assert(!root(NAN,&x));assert(root(10000,&x)&&fabs(x-100)<1e-12);assert(!root(1e-7,&x)&&fabs(x-100)<1e-12);puts("10001 grid values; domain boundaries and invalid input: PASS");}
