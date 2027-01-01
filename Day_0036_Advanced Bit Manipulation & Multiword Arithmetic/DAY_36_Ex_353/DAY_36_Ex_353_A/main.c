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

typedef struct{uint32_t hi,lo;} Words;
static bool shift(Words *a,unsigned n,bool *lost){if(!a||!lost||n>64U)return false;bool l=false;while(n--!=0U){l=l||(a->hi>>31)!=0U;a->hi=(a->hi<<1)|(a->lo>>31);a->lo<<=1;}*lost=l;return true;}
int main(void){uint64_t x=UINT64_C(0x8000000180000001);for(unsigned n=0;n<=64U;++n){Words w={(uint32_t)(x>>32),(uint32_t)x};bool lost;CHECK(shift(&w,n,&lost));uint64_t actual=((uint64_t)w.hi<<32)|w.lo;CHECK(actual==(n==64U?0U:x<<n));CHECK(lost==(n==0U?false:n==64U?x!=0U:(x>>(64U-n))!=0U));}puts("All 65 shift counts and lost-bit flags PASS");}
