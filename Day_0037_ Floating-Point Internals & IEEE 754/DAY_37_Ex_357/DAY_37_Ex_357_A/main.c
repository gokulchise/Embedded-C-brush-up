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

_Static_assert(sizeof(float)==sizeof(uint32_t)&&FLT_RADIX==2&&FLT_MANT_DIG==24&&FLT_MAX_EXP==128,"Requires binary32 float");
static uint32_t bits(float x){uint32_t u;memcpy(&u,&x,sizeof u);return u;}
int main(void){CHECK(bits(1.0f)==0x3F800000U);uint32_t u=bits(-13.25f);CHECK(u==0xC1540000U);printf("-13.25: 0x%08" PRIX32 " sign=%" PRIu32 " exponent=%" PRIu32 " fraction=0x%06" PRIX32 "\n",u,u>>31,(u>>23)&255U,u&0x7FFFFFU);puts("Binary32 fields PASS");}
