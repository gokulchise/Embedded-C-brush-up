#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>

/* CRC-protected telemetry frame */
typedef struct{uint8_t id;uint16_t value;} Sample;
static uint8_t crc(const uint8_t *a,size_t n){uint8_t c=0;for(size_t i=0;i<n;i++){c^=a[i];for(unsigned j=0;j<8;j++)c=(uint8_t)(((unsigned)c<<1)^((c&128U)?7U:0U));}return c;}
static void encode(Sample s,uint8_t out[4]){out[0]=s.id;out[1]=(uint8_t)(s.value>>8);out[2]=(uint8_t)s.value;out[3]=crc(out,3);}
static bool decode(const uint8_t *a,size_t n,Sample *out){if(!a||!out||n!=4||crc(a,3)!=a[3])return false;*out=(Sample){a[0],(uint16_t)(((unsigned)a[1]<<8)|a[2])};return true;}

int main(void)
{
const uint8_t check[]={49,50,51,52,53,54,55,56,57};assert(crc(check,9)==0xF4);for(unsigned i=0;i<256;i++){Sample s={(uint8_t)i,(uint16_t)(i*257U)},v;uint8_t a[4];encode(s,a);assert(decode(a,4,&v)&&v.id==s.id&&v.value==s.value);for(unsigned k=0;k<32;k++){a[k/8]^=(uint8_t)(1U<<(k%8));v=(Sample){99,999};assert(!decode(a,4,&v)&&v.id==99&&v.value==999);a[k/8]^=(uint8_t)(1U<<(k%8));}}puts("256 frames; 8192 single-bit corruptions rejected: PASS");
return 0;
}
