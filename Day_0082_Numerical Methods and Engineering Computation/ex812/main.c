#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <inttypes.h>
#include <stdio.h>
#include <math.h>

static double sum(const double *a,size_t n){double s=0,c=0;for(size_t i=0;i<n;i++){double y=a[i]-c,t=s+y;c=(t-s)-y;s=t;}return s;}
int main(void){double a[1001];a[0]=1e16;for(size_t i=1;i<1001;i++)a[i]=1;double naive=0;for(size_t i=0;i<1001;i++)naive+=a[i];double k=sum(a,1001);assert(k==1e16+1000&&naive==1e16);assert(sum(a,0)==0);printf("Naive=%.0f compensated=%.0f: PASS\n",naive,k);}
