#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <inttypes.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"FAIL %s:%d: %s\n",__FILE__,__LINE__,#x); exit(EXIT_FAILURE); } } while (0)
typedef struct {uint32_t wait,execution,response,late;} Metrics;
static bool metrics(uint32_t r,uint32_t s,uint32_t f,uint32_t deadline,Metrics *out){uint32_t w=s-r,e=f-s,total=f-r;if(!out||total>=UINT32_C(0x80000000)||w>total||e>total||deadline>=UINT32_C(0x80000000))return false;*out=(Metrics){w,e,total,total>deadline?total-deadline:0};return true;}
int main(void){Metrics m={0};CHECK(metrics(100,103,112,10,&m));CHECK(m.wait==3&&m.execution==9&&m.response==12&&m.late==2);CHECK(!metrics(100,99,112,10,&m)&&m.late==2);CHECK(metrics(UINT32_MAX-2,0,2,5,&m)&&m.response==5);puts("Wait=3 execution=9 response=12 lateness=2 ms; wrap: PASS");}
