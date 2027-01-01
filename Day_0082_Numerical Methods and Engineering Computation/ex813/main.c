#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <inttypes.h>
#include <stdio.h>
#include <math.h>

typedef struct{unsigned n;double mean,m2;} Stats;
static bool push(Stats *s,double x){if(!s||!isfinite(x)||fabs(x)>1e6||s->n>=10000)return false;s->n++;double d=x-s->mean;s->mean+=d/s->n;s->m2+=d*(x-s->mean);return true;}
static bool variance(const Stats *s,double *out){if(!out||s->n<2)return false;*out=s->m2/(s->n-1);return true;}
int main(void){Stats s={0};double a[128];for(unsigned i=0;i<128;i++){a[i]=100000+(double)(i%11);assert(push(&s,a[i]));double m=0,v=0;for(unsigned j=0;j<=i;j++)m+=a[j];m/=i+1;assert(fabs(m-s.mean)<1e-9);if(i){for(unsigned j=0;j<=i;j++){double d=a[j]-m;v+=d*d;}double r;assert(variance(&s,&r)&&fabs(r-v/i)<1e-8);}}assert(!push(&s,NAN)&&s.n==128);puts("128 mean prefixes; 127 variance comparisons: PASS");}
