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

static float normalize(float x){return x==0.0f?0.0f:x;}
int main(void){float n=-0.0f,p=0.0f;CHECK(n==p&&signbit(n)&&!signbit(p));CHECK(!signbit(normalize(n)));CHECK(normalize(-2.5f)==-2.5f);CHECK(isnan(normalize(NAN)));printf("-0 == +0: YES; normalized sign: %d\n",signbit(normalize(n))?1:0);puts("Signed zero policy PASS");}
