#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"FAIL line %d: %s\n",__LINE__,#x); exit(EXIT_FAILURE); } } while(0)
#include "diag.h"
int main(void){Trace r={0};for(uint32_t i=1;i<=6;++i)trace(&r,i);CHECK(r.n==4&&r.lost==2);for(unsigned i=0;i<4;++i)CHECK(r.a[(r.head+i)%4U]==i+3U);r.lost=UINT32_MAX;trace(&r,7);CHECK(r.lost==UINT32_MAX);puts("Latest=3,4,5,6 lost=2; saturation: PASS");}
