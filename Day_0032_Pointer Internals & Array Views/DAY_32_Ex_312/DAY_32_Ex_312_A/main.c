#include "check.h"
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
static bool take_u16(const uint8_t **cursor,size_t *remaining,uint16_t *out)
{
    if(!cursor || !remaining || !out || !*cursor || *remaining<2U) return false;
    const uint8_t *p=*cursor;
    uint16_t v=(uint16_t)(((uint32_t)p[0]<<8U)|p[1]);
    *out=v;*cursor=p+2;*remaining-=2U;return true;
}
int main(void)
{
    const uint8_t bytes[]={0x12,0x34,0xAB,0xCD,0xEF};
    const uint8_t *p=bytes;size_t n=sizeof bytes;uint16_t v=0;
    CHECK(take_u16(&p,&n,&v)&&v==0x1234U);printf("0x%04X\n",(unsigned)v);
    CHECK(take_u16(&p,&n,&v)&&v==0xABCDU);printf("0x%04X\n",(unsigned)v);
    CHECK(!take_u16(&p,&n,&v)&&p==bytes+4&&n==1&&v==0xABCDU);
    CHECK(!take_u16(NULL,&n,&v));CHECK(!take_u16(&p,NULL,&v));
    puts("Cursor and output preserved on failure: PASS");return 0;
}
