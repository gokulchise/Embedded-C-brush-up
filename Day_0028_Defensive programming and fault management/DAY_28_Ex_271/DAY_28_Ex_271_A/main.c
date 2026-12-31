#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <inttypes.h>
#include <string.h>
#include <stdlib.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"FAIL line %d: %s\n",__LINE__,#x); exit(EXIT_FAILURE); } } while (0)
static bool encode(unsigned addr,bool read,uint8_t *out)
{
    if(!out || addr<0x08U || addr>0x77U) return false;
    *out=(uint8_t)((addr<<1U)|(read?1U:0U)); return true;
}
int main(void)
{
    uint8_t w=0,r=0; CHECK(encode(0x48,false,&w) && encode(0x48,true,&r));
    CHECK(w==0x90 && r==0x91); CHECK(!encode(0x90,false,&w) && w==0x90);
    CHECK(!encode(0x07,false,&w) && !encode(0x78,true,&r)); CHECK(!encode(0x48,true,NULL));
    for(unsigned a=8;a<=0x77;a++) { uint8_t x; CHECK(encode(a,false,&x) && x==a*2U); CHECK(encode(a,true,&x) && x==a*2U+1U); }
    printf("Address 0x48 -> write 0x%02X, read 0x%02X; PASS\n",(unsigned)w,(unsigned)r);
}
