#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
int main(void)
{
    assert(crc((const uint8_t *)"123456789",9)==0x4B37);
    uint8_t a[]=
    {
        1,3,0,0,0,10
    } ;
    assert(crc(a,6)==0xCDC5);
    puts("2 known CRC vectors: PASS");
    return 0;
}
