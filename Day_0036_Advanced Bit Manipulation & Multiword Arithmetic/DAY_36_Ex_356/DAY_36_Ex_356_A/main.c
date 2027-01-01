#include <stdint.h>
#include <inttypes.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <string.h>
#include <math.h>
#include <float.h>
#include <fenv.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"FAIL line %d: %s\n",__LINE__,#x); exit(EXIT_FAILURE); } } while (0)

typedef struct{uint16_t hi;uint32_t lo;} Counter;
static bool advance(Counter *c,uint32_t pulses){if(!c)return false;uint64_t l=(uint64_t)c->lo+pulses;uint32_t h=(uint32_t)c->hi+(uint32_t)(l>>32);if(h>UINT16_MAX)return false;*c=(Counter){(uint16_t)h,(uint32_t)l};return true;}
static bool encode(const Counter *c,uint8_t *out,size_t n){if(!c||!out||n<6U)return false;out[0]=(uint8_t)(c->hi>>8);out[1]=(uint8_t)c->hi;for(unsigned i=0;i<4U;++i)out[i+2U]=(uint8_t)(c->lo>>(24U-8U*i));return true;}
int main(void){Counter c={0x1234U,UINT32_MAX};CHECK(advance(&c,1)&&c.hi==0x1235U&&c.lo==0);uint8_t b[6];CHECK(encode(&c,b,sizeof b));CHECK(b[0]==0x12&&b[1]==0x35);for(size_t i=0;i<sizeof b;++i)printf("%02X%s",(unsigned)b[i],i==5?"\n":" ");c=(Counter){UINT16_MAX,UINT32_MAX};CHECK(!advance(&c,1)&&c.hi==UINT16_MAX&&c.lo==UINT32_MAX);CHECK(!encode(&c,b,5)&&b[0]==0x12);puts("Carry, overflow rollback and snapshot bounds PASS");}
