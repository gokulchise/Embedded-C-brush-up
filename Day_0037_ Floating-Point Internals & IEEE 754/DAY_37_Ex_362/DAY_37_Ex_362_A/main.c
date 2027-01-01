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

int main(void){volatile float normal=FLT_MIN;float half=normal/2.0f;float tiny=nextafterf(0.0f,1.0f);CHECK(fpclassify(normal)==FP_NORMAL);CHECK(fpclassify(half)==FP_SUBNORMAL&&half>0.0f);CHECK(tiny==FLT_TRUE_MIN&&fpclassify(tiny)==FP_SUBNORMAL);printf("FLT_MIN=%.9g half=%.9g FLT_TRUE_MIN=%.9g\n",(double)normal,(double)half,(double)tiny);puts("Gradual underflow PASS");}
