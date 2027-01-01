#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>

/* In-place sorted deduplication */
static size_t unique(int *a,size_t n){
    size_t w=0;
    for(size_t r=0;r<n;r++)if(!w||a[r]!=a[w-1])a[w++]=a[r];
    return w;
}

int main(void)
{
int a[]={1,1,2,2,2,5,7,7};int exp[]={1,2,5,7};
assert(unique(a,8)==4&&!memcmp(a,exp,sizeof exp));assert(unique(a,0)==0);
puts("Unique IDs: 1 2 5 7; PASS");
return 0;
}
