#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <inttypes.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"FAIL %s:%d: %s\n", __FILE__, __LINE__, #x); exit(EXIT_FAILURE); } } while (0)
static bool normalize(uint16_t raw,unsigned bits,uint16_t *out){if(!out||bits<8||bits>16)return false;
    uint32_t max=(UINT32_C(1)<<bits)-1U;if(raw>max)return false;
    *out=(uint16_t)(((uint32_t)raw*10000U+max/2U)/max);return true;}
int main(void){uint16_t v;const unsigned widths[]={8,10,12,16};for(size_t i=0;i<4;++i){unsigned b=widths[i];uint32_t max=(UINT32_C(1)<<b)-1U;
    CHECK(normalize(0,b,&v)&&v==0);CHECK(normalize((uint16_t)max,b,&v)&&v==10000);CHECK(normalize((uint16_t)((max+1U)/2U),b,&v));printf("%u-bit midpoint=%u/10000\n",b,(unsigned)v);
    for(uint32_t raw=0;raw<=max;++raw){uint16_t next;CHECK(normalize((uint16_t)raw,b,&next)&&next<=10000);if(raw){uint16_t prev;CHECK(normalize((uint16_t)(raw-1U),b,&prev)&&next>=prev);}}}
    v=123;CHECK(!normalize(4096,12,&v)&&v==123);CHECK(!normalize(0,0,&v)&&v==123);puts("70912 raw codes; endpoints and monotonicity: PASS");}
