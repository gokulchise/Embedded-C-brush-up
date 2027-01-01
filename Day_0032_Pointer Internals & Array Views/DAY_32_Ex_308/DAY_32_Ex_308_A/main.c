#include "check.h"
#include <stdbool.h>
#include <stdint.h>
#include <inttypes.h>
#include <stddef.h>
static bool sum(const uint16_t *a,size_t n,uint64_t *out)
{
    if(!out || (!a && n!=0U)) return false;
    if(n==0U){*out=0U;return true;}
    uint64_t s=0;
    const uint16_t *end=a+n;
    for(const uint16_t *p=a;p!=end;++p){
        if(s>UINT64_MAX-*p) return false;
        s+=*p;
    }
    *out=s;return true;
}
int main(void)
{
    const uint16_t a[]={10,20,30,40};uint64_t s=99;
    CHECK(sum(a,4,&s)&&s==100U);printf("Sum=%" PRIu64 "\n",s);
    CHECK(!sum(NULL,1,&s)&&s==100U);
    CHECK(!sum(a,4,NULL));
    CHECK(sum(NULL,0,&s)&&s==0U);
    CHECK(sum(a+4,0,&s)&&s==0U);
    puts("One-past and empty ranges: PASS");return 0;
}
