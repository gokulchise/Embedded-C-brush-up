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
static bool add(Words a,Words b,Words *o){uint64_t l=(uint64_t)a.lo+b.lo;uint64_t h=(uint64_t)a.hi+b.hi+(l>>32);*o=(Words){(uint32_t)h,(uint32_t)l};return (h>>32)!=0U;}
int main(void){Words o;CHECK(!add((Words){1,UINT32_MAX},(Words){0,1},&o)&&o.hi==2&&o.lo==0);printf("Sum=%08" PRIX32 "%08" PRIX32 "\n",o.hi,o.lo);CHECK(add((Words){UINT32_MAX,UINT32_MAX},(Words){0,1},&o)&&o.hi==0&&o.lo==0);puts("Carry-out PASS");}
