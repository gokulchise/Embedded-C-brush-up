#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>

/* Operation-count instrumentation */
typedef struct{size_t cmp,shift;} Cost;
static Cost sort(int *a,size_t n){Cost c={0};for(size_t i=1;i<n;i++){int x=a[i];size_t j=i;while(j){++c.cmp;if(a[j-1]<=x)break;a[j]=a[j-1];--j;++c.shift;}a[j]=x;}return c;}

int main(void)
{
int a[64];for(size_t n=1;n<=64;n++){for(size_t i=0;i<n;i++)a[i]=(int)(n-i);Cost c=sort(a,n);assert(c.cmp==n*(n-1)/2&&c.shift==c.cmp);for(size_t i=0;i<n;i++)assert(a[i]==(int)i+1);}puts("64 descending lengths; n=64 comparisons=2016: PASS");
return 0;
}
