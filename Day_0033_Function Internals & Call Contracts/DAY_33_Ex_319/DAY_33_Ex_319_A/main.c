#include "check.h"
#include <stdint.h>
#include <inttypes.h>
#include <stdbool.h>
#include <stddef.h>
#define MAX_DEPTH 16U
static uint64_t recursive_sum(const uint32_t *a,size_t n)
{
    if(n==0U) return 0;
    return (uint64_t)a[0]+recursive_sum(a+1,n-1U);
}
static bool sum(const uint32_t *a,size_t n,uint64_t *out)
{
    if(!out||n>MAX_DEPTH||(!a&&n)) return false;
    *out=recursive_sum(a,n);return true;
}
int main(void)
{
    uint32_t a[17];for(size_t i=0;i<17U;++i) a[i]=UINT32_MAX;
    uint64_t v=0;CHECK(sum(a,16,&v)&&v==UINT64_C(68719476720));
    printf("16-value sum=%" PRIu64 "\n",v);
    CHECK(!sum(a,17,&v)&&v==UINT64_C(68719476720));
    CHECK(sum(NULL,0,&v)&&v==0);CHECK(!sum(NULL,1,&v));
    puts("Recursion depth contract: PASS");return 0;
}
