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

_Static_assert(sizeof(float)==4&&FLT_RADIX==2&&FLT_MANT_DIG==24&&FLT_MAX_EXP==128,"Requires binary32");
static uint32_t key(float x){uint32_t u;memcpy(&u,&x,sizeof u);uint32_t magnitude=u&0x7FFFFFFFU;return (u>>31)?0x80000000U-magnitude:0x80000000U+magnitude;}
static bool distance(float a,float b,uint32_t *out){if(!out||!isfinite(a)||!isfinite(b))return false;uint32_t x=key(a),y=key(b);*out=x>y?x-y:y-x;return true;}
int main(void){float a=1.0f,b=nextafterf(a,INFINITY);uint32_t d;CHECK(distance(a,b,&d)&&d==1);printf("Spacing at 1 = %.9g; ULP distance=%" PRIu32 "\n",(double)(b-a),d);CHECK(distance(-0.0f,0.0f,&d)&&d==0);CHECK(distance(-FLT_TRUE_MIN,FLT_TRUE_MIN,&d)&&d==2);CHECK(distance(-1.0f,nextafterf(-1.0f,-INFINITY),&d)&&d==1);CHECK(!distance(NAN,a,&d));puts("ULP and zero policy PASS");}
