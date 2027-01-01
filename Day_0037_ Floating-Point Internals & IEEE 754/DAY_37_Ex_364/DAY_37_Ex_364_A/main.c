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

int main(void){volatile float x=1e20f,y=1e20f;float naive=sqrtf(x*x+y*y),safe=hypotf(x,y);CHECK(isinf(naive));CHECK(isfinite(safe));CHECK(fabsf(safe/1e20f-sqrtf(2.0f))<1e-6f);CHECK(hypotf(3.0f,4.0f)==5.0f);printf("Naive=%g hypotf=%.9g\n",(double)naive,(double)safe);puts("Magnitude PASS");}
