#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
int main(void)
{
    uint8_t a[5];
    for(unsigned f=1;f<128;f++)for(unsigned c=1;c<=4;c++)
    {
        assert(exception(1,(uint8_t)f,(uint8_t)c,a));
        assert(a[1]==f+128&&a[2]==c&&crc(a,5)==0);
    }
    assert(!exception(0,3,2,a));
    puts("508 exception frames: PASS");
    return 0;
}
