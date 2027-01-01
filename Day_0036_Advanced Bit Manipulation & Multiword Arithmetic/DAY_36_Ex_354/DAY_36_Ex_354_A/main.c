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

static uint64_t mul(uint32_t a,uint32_t b){uint32_t al=a&0xffffU,ah=a>>16,bl=b&0xffffU,bh=b>>16;return (uint64_t)(al*bl)+((uint64_t)(ah*bl)<<16)+((uint64_t)(al*bh)<<16)+((uint64_t)(ah*bh)<<32);}
int main(void){uint32_t values[]={0,1,65535,65536,0x12345678U,UINT32_MAX};for(size_t i=0;i<6;++i)for(size_t j=0;j<6;++j)CHECK(mul(values[i],values[j])==(uint64_t)values[i]*values[j]);printf("Max product=0x%016" PRIX64 "; partial products PASS\n",mul(UINT32_MAX,UINT32_MAX));}
