#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <inttypes.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"FAIL %s:%d: %s\n", __FILE__, __LINE__, #x); exit(EXIT_FAILURE); } } while (0)
static bool encode(uint32_t v,uint8_t *p,size_t n){if(!p||n<3||v>UINT32_C(0xFFFFFF))return false;
    p[0]=(uint8_t)(v>>16);p[1]=(uint8_t)(v>>8);p[2]=(uint8_t)v;return true;}
static bool decode(const uint8_t *p,size_t n,uint32_t *v){if(!p||!v||n<3)return false;*v=((uint32_t)p[0]<<16)|((uint32_t)p[1]<<8)|p[2];return true;}
int main(void){uint8_t b[3];uint32_t v;CHECK(encode(UINT32_C(0x123456),b,3));CHECK(decode(b,3,&v)&&v==UINT32_C(0x123456));printf("%02" PRIX8 " %02" PRIX8 " %02" PRIX8 "\n",b[0],b[1],b[2]);
    CHECK(!encode(UINT32_C(0x1000000),b,3)&&b[0]==0x12);CHECK(!decode(b,2,&v)&&v==UINT32_C(0x123456));
    const uint32_t cases[]={0,1,255,256,65535,65536,0xFFFFFF};for(size_t i=0;i<sizeof cases/sizeof cases[0];++i){CHECK(encode(cases[i],b,3)&&decode(b,3,&v)&&v==cases[i]);}puts("24-bit boundaries and rollback: PASS");}
