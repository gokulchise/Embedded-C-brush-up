/* Exercise 759: Fractional resource allocation */
#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
typedef struct {unsigned available, rate;} Load;
static unsigned allocate(Load *a,size_t n,unsigned b){for(size_t i=1;i<n;++i){Load x=a[i];size_t j=i;while(j&&a[j-1].rate<x.rate){a[j]=a[j-1];--j;}a[j]=x;}unsigned value=0;for(size_t i=0;i<n&&b;++i){unsigned k=b<a[i].available?b:a[i].available;b-=k;value+=k*a[i].rate;}return value;}
int main(void){for(unsigned b=0;b<=12;++b){Load a[]={{4,2},{3,5},{5,3}};unsigned best=0;for(unsigned x=0;x<=4;++x)for(unsigned y=0;y<=3;++y)for(unsigned z=0;z<=5;++z)if(x+y+z<=b&&2*x+5*y+3*z>best)best=2*x+5*y+3*z;assert(allocate(a,3,b)==best);}puts("13 budgets compared with exhaustive allocations: PASS");return 0;}
