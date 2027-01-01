#include "check.h"
#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
static uint16_t avg4(const uint16_t a[static 4])
{
    uint32_t sum=0;
    for(size_t i=0;i<4U;++i) sum+=a[i];
    return (uint16_t)((sum+2U)/4U);
}
static bool average(const uint16_t *a,size_t n,uint16_t *out)
{
    if(!a||!out||n<4U) return false;
    *out=avg4(a);return true;
}
int main(void)
{
    const uint16_t a[]={100,200,300,400};uint16_t v=0;
    CHECK(average(a,4,&v)&&v==250);printf("Average=%u\n",(unsigned)v);
    CHECK(!average(a,3,&v)&&v==250);CHECK(!average(NULL,4,&v));
    CHECK(!average(a,4,NULL));
    const uint16_t full[]={65535,65535,65535,65535};
    CHECK(average(full,4,&v)&&v==65535);
    puts("Minimum extent and bounded wrapper: PASS");return 0;
}
