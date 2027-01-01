#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>

/* Sorting metamorphic properties */
static void sort(int *a,size_t n){for(size_t i=1;i<n;i++){int x=a[i];size_t j=i;while(j&&a[j-1]>x){a[j]=a[j-1];--j;}a[j]=x;}}

int main(void)
{
for(unsigned m=0;m<729;m++){unsigned x=m;int a[6],b[6],c[6];for(size_t i=0;i<6;i++){a[i]=(int)(x%3);x/=3;b[5-i]=a[i];}sort(a,6);sort(b,6);memcpy(c,a,sizeof a);sort(c,6);assert(!memcmp(a,b,sizeof a)&&!memcmp(a,c,sizeof a));for(size_t i=1;i<6;i++)assert(a[i-1]<=a[i]);}puts("729 reversal and idempotence cases: PASS");
return 0;
}
