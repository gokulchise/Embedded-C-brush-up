#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <inttypes.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"FAIL %s:%d: %s\n",__FILE__,__LINE__,#x); exit(EXIT_FAILURE); } } while (0)
static uint32_t delay(uint32_t now,uint32_t period){return now+period;}
static uint32_t phase(uint32_t due,uint32_t period){return due+period;}
int main(void){CHECK(delay(130,100)==230);CHECK(phase(100,100)==200);CHECK(delay(UINT32_MAX,2)==1);CHECK(phase(UINT32_MAX,2)==1);puts("Fixed delay=230 ms; phase locked=200 ms: PASS");}
