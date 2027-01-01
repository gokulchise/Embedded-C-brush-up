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

static bool mask(unsigned w,uint32_t *out){
    if(!out || w>32U) return false;
    *out=w==32U?UINT32_MAX:(UINT32_C(1)<<w)-1U;
    return true;
}
int main(void){uint32_t m=0; for(unsigned w=0;w<=32U;++w){CHECK(mask(w,&m)); CHECK(m==(uint32_t)((UINT64_C(1)<<w)-1U));} CHECK(!mask(33,&m)&&m==UINT32_MAX); CHECK(!mask(1,NULL)); printf("32-bit mask=0x%08" PRIX32 "; all 33 widths PASS\n",m);}
