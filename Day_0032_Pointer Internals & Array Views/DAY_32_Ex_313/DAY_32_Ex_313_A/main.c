#include "check.h"
#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
static void add_one(uint32_t *restrict dst,const uint32_t *restrict src,size_t n)
{
    for(size_t i=0;i<n;++i) dst[i]=src[i]+UINT32_C(1);
}
static bool transform(uint32_t *base,size_t cap,size_t dst,size_t src,size_t n)
{
    if(dst>cap || src>cap || n>cap-dst || n>cap-src) return false;
    if(n==0U) return true;
    if(!base) return false;
    size_t distance=dst>=src?dst-src:src-dst;
    if(distance<n) return false;
    add_one(base+dst,base+src,n);return true;
}
int main(void)
{
    uint32_t a[]={1,2,3,0,0,0};
    CHECK(transform(a,6,3,0,3));CHECK(a[3]==2&&a[4]==3&&a[5]==4);
    CHECK(!transform(a,6,2,0,3)&&a[2]==3);
    CHECK(!transform(a,6,0,0,1));CHECK(!transform(a,6,0,5,2));
    CHECK(!transform(a,6,SIZE_MAX,0,1));CHECK(transform(NULL,0,0,0,0));
    puts("Transformed: 2 3 4");puts("Disjoint restrict contract: PASS");return 0;
}
