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

_Static_assert(sizeof(float)==sizeof(uint32_t)&&FLT_RADIX==2&&FLT_MANT_DIG==24&&FLT_MAX_EXP==128,"Requires binary32");
static bool decode(const uint8_t *b,size_t n,float *out){if(!b||!out||n!=4)return false;uint32_t u=((uint32_t)b[0]<<24)|((uint32_t)b[1]<<16)|((uint32_t)b[2]<<8)|b[3];if(((u>>23)&255U)==255U)return false;float f;memcpy(&f,&u,sizeof f);if(!isfinite(f)||f< -40.0f||f>125.0f)return false;*out=f==0.0f?0.0f:f;return true;}
int main(void){float one=1.0f;uint32_t u;memcpy(&u,&one,sizeof u);CHECK(u==0x3F800000U);const uint8_t good[]={0x42,0x12,0,0},nan[]={0x7F,0x80,0,1},inf[]={0x7F,0x80,0,0},hot[]={0x42,0xFC,0,0},cold[]={0xC2,0x24,0,0},zero[]={0x80,0,0,0},min[]={0xC2,0x20,0,0},max[]={0x42,0xFA,0,0};float last=0;CHECK(decode(good,4,&last)&&last==36.5f);printf("Accepted temperature=%.1f C\n",(double)last);CHECK(!decode(nan,4,&last)&&last==36.5f);CHECK(!decode(inf,4,&last)&&last==36.5f);CHECK(!decode(hot,4,&last)&&last==36.5f);CHECK(!decode(cold,4,&last)&&last==36.5f);for(size_t n=0;n<4;++n)CHECK(!decode(good,n,&last)&&last==36.5f);CHECK(!decode(NULL,4,&last));CHECK(decode(min,4,&last)&&last==-40);CHECK(decode(max,4,&last)&&last==125);CHECK(decode(zero,4,&last)&&last==0&&!signbit(last));puts("NaN/Inf/range/length rejection, endpoints and zero normalization PASS");}
