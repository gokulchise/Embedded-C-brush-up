#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <inttypes.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"FAIL %s:%d: %s\n", __FILE__, __LINE__, #x); exit(EXIT_FAILURE); } } while (0)
static bool ticks(uint32_t ms,uint32_t hz,uint32_t *out){if(!out||!hz)return false;uint64_t p=(uint64_t)ms*hz;
    uint64_t v=p/1000U+(p%1000U!=0U?1U:0U);if(v>UINT32_MAX)return false;*out=(uint32_t)v;return true;}
int main(void){uint32_t v=0;CHECK(ticks(1,128,&v)&&v==1);printf("1 ms @ 128 Hz = %" PRIu32 " tick\n",v);CHECK(ticks(100,128,&v)&&v==13);printf("100 ms @ 128 Hz = %" PRIu32 " ticks\n",v);
    CHECK(ticks(1000,128,&v)&&v==128);CHECK(!ticks(UINT32_MAX,UINT32_MAX,&v)&&v==128);CHECK(!ticks(1,0,&v)&&v==128);CHECK(ticks(0,128,&v)&&v==0);puts("Ceiling and overflow: PASS");}
