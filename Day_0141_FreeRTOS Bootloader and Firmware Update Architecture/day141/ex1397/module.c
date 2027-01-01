#include "module.h"
#include "demo.h"

static bool extent(uint32_t slot, uint32_t off, uint32_t len)
{
    return len && !(off & 3U) && !(len & 3U) && off <= slot && len <= slot-off;
}

void run_demo(void)
{
unsigned n=0;
for(unsigned o=0;o<128;++o) for(unsigned l=0;l<128;++l){
 bool ref=l!=0 && o%4==0 && l%4==0 && o+l<=96;
 CHECK(extent(96,o,l)==ref); ++n;
}
CHECK(!extent(UINT32_MAX,UINT32_MAX-3,8));
printf("%u image extent cases: PASS\n",n);
}
