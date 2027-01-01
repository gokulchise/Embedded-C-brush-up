#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>

/* Two-pointer capability intersection */
static size_t intersect(const unsigned *a,size_t n,const unsigned *b,size_t m,unsigned *out){
    size_t i=0,j=0,k=0;
    while(i<n&&j<m){if(a[i]<b[j])++i;else if(a[i]>b[j])++j;else{out[k++]=a[i];++i;++j;}}
    return k;
}

int main(void)
{
unsigned a[]={1,3,5,9},b[]={2,3,9,10},o[4]={0};
assert(intersect(a,4,b,4,o)==2&&o[0]==3&&o[1]==9);
assert(intersect(a,0,b,4,o)==0);puts("Common IDs: 3 9; PASS");
return 0;
}
