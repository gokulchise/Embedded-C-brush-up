#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <inttypes.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"FAIL %s:%d: %s\n",__FILE__,__LINE__,#x); exit(EXIT_FAILURE); } } while (0)
typedef struct {uint32_t limit,used;unsigned overruns;} Budget;
static bool admit(Budget b,uint32_t estimate){return b.used<=b.limit&&estimate<=b.limit-b.used;}
static void charge(Budget *b,uint32_t actual){if(actual>UINT32_MAX-b->used)b->used=UINT32_MAX;else b->used+=actual;if(b->used>b->limit&&b->overruns<UINT_MAX)++b->overruns;}
int main(void){Budget b={10,0,0};CHECK(admit(b,6));charge(&b,6);CHECK(!admit(b,5));CHECK(admit(b,4));charge(&b,5);CHECK(b.used==11&&b.overruns==1&&!admit(b,1));puts("Budget=10 used=11 overrun=1; admission: PASS");}
