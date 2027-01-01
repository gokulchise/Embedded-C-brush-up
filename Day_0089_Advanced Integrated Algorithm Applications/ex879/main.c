#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>

/* Verified majority vote */
static bool majority(const int *a,size_t n,int *out){if(!out||(!a&&n)||!n)return false;size_t c=0;int k=0;for(size_t i=0;i<n;i++){if(!c){k=a[i];c=1;}else if(a[i]==k)++c;else --c;}c=0;for(size_t i=0;i<n;i++)if(a[i]==k)++c;if(c<=n/2)return false;*out=k;return true;}

int main(void)
{
for(unsigned m=0;m<6561;m++){unsigned x=m,h[3]={0};int a[8],v=99,ref=99;for(size_t i=0;i<8;i++){a[i]=(int)(x%3);++h[x%3];x/=3;}for(unsigned i=0;i<3;i++)if(h[i]>4)ref=(int)i;assert(majority(a,8,&v)==(ref!=99)&&v==ref);}puts("6561 majority arrays; no-majority rollback: PASS");
return 0;
}
