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

int main(void){volatile float a=1.0f+0x1p-23f,b=1.0f-0x1p-23f;volatile float product=a*b;float separate=product-1.0f;float fused=fmaf(a,b,-1.0f);CHECK(separate==0.0f);CHECK(fused==-0x1p-46f);printf("Separate=%.9g Fused=%.9g\n",(double)separate,(double)fused);puts("Intermediate rounding PASS");}
