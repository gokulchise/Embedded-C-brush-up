#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <inttypes.h>
#include <stdio.h>
#include <math.h>

static const unsigned x[]={0,1000,2000,4095};static const double y[]={0,800,1900,3300};
static bool interp(unsigned v,double *out){if(!out||v>x[3])return false;size_t l=0,r=3;while(r-l>1){size_t m=l+(r-l)/2;if(v<x[m])r=m;else l=m;}*out=y[l]+(y[r]-y[l])*(double)(v-x[l])/(x[r]-x[l]);return true;}
int main(void){for(unsigned i=0;i<=4095;i++){double v,ref=0;assert(interp(i,&v));for(size_t j=0;j<3;j++)if(i>=x[j]&&i<=x[j+1]){ref=y[j]+(y[j+1]-y[j])*(double)(i-x[j])/(x[j+1]-x[j]);break;}assert(fabs(v-ref)<1e-10);}double v=9;assert(!interp(4096,&v)&&v==9);assert(interp(1500,&v));printf("ADC 1500 -> %.2f mV; 4096 queries: PASS\n",v);}
