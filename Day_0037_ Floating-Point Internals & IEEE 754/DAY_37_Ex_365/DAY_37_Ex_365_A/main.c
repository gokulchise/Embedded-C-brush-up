#include <stdint.h>
#include <inttypes.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <string.h>
#include <math.h>
#include <float.h>
#include <fenv.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"FAIL line %d: %s\n",__LINE__,#x); exit(EXIT_FAILURE); } } while (0)

static bool rms(const float *a,size_t n,float *out){if(!a||!out||n==0||n>256)return false;double scale=0;for(size_t i=0;i<n;++i){if(!isfinite(a[i]))return false;double v=fabs((double)a[i]);if(v>scale)scale=v;}double sum=0;if(scale!=0){for(size_t i=0;i<n;++i){double v=(double)a[i]/scale;sum+=v*v;}}double r=scale*sqrt(sum/(double)n);if(r>FLT_MAX)return false;*out=(float)r;return true;}
int main(void){float a[]={3,4},big[]={FLT_MAX,-FLT_MAX},zero[]={0,0},bad[]={NAN};float v;CHECK(rms(a,2,&v)&&fabsf(v-sqrtf(12.5f))<1e-6f);printf("RMS(3,4)=%.6f\n",(double)v);CHECK(rms(big,2,&v)&&v==FLT_MAX);CHECK(rms(zero,2,&v)&&v==0);CHECK(!rms(bad,1,&v)&&v==0);CHECK(!rms(a,0,&v));puts("Scaled RMS and invalid input PASS");}
