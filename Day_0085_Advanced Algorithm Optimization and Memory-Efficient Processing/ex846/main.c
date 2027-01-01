#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>

/* Capstone: packed 12-bit ADC telemetry */
static bool pack(const uint16_t *a,size_t n,uint8_t *out,size_t cap,size_t *len){
    if(!a||!out||!len||!n||n>16||n%2||cap<3*(n/2))return false;
    for(size_t i=0;i<n;i++)if(a[i]>4095)return false;
    for(size_t i=0,j=0;i<n;i+=2,j+=3){uint16_t x=a[i],y=a[i+1];
        out[j]=(uint8_t)x;out[j+1]=(uint8_t)((x>>8)|((y&15U)<<4));out[j+2]=(uint8_t)(y>>4);}
    *len=3*(n/2);return true;
}
static bool unpack(const uint8_t *a,size_t n,uint16_t *out,size_t cap,size_t *len){
    if(!a||!out||!len||!n||n>24||n%3||cap<2*(n/3))return false;
    for(size_t i=0,j=0;i<n;i+=3,j+=2){out[j]=(uint16_t)(a[i]|((uint16_t)(a[i+1]&15U)<<8));
        out[j+1]=(uint16_t)((a[i+1]>>4)|((uint16_t)a[i+2]<<4));}
    *len=2*(n/3);return true;
}

int main(void)
{
uint8_t b[24]={0};uint16_t a[2],o[2];size_t bytes,nn;
for(unsigned x=0;x<4096;x++)for(unsigned y=0;y<4096;y+=257){a[0]=(uint16_t)x;a[1]=(uint16_t)y;
    assert(pack(a,2,b,sizeof b,&bytes)&&bytes==3);assert(unpack(b,bytes,o,2,&nn)&&nn==2&&o[0]==a[0]&&o[1]==a[1]);}
a[0]=0xABC;a[1]=0x123;assert(pack(a,2,b,3,&bytes));printf("Example: %02X %02X %02X\n",(unsigned)b[0],(unsigned)b[1],(unsigned)b[2]);
a[1]=4096;assert(!pack(a,2,b,3,&bytes)&&bytes==3&&b[0]==0xBC&&b[1]==0x3A&&b[2]==0x12);
assert(!pack(a,1,b,3,&bytes));assert(!unpack(b,2,o,2,&nn));
puts("65536 pair round-trips; invalid rollback: PASS");
return 0;
}
