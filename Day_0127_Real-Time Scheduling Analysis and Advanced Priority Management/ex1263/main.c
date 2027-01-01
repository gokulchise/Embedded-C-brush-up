#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
int main(void)
{
    for(uint32_t a=0;a<64;++a)for(unsigned d=1;d<=16;++d)for(unsigned w=0;w<=16;++w)
    {
        int64_t s=99;
        assert(slack(UINT32_MAX-4U,UINT32_MAX-4U+a,(uint16_t)d,(uint16_t)w,&s)&&s==(int64_t)d-a-w);
    }
    puts("17408 slack cases: PASS");
    return 0;
}
