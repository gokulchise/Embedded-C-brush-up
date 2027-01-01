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
static bool sub(Words a,Words b,Words *o){uint64_t rhs=(uint64_t)b.hi+(a.lo<b.lo?1U:0U);*o=(Words){(uint32_t)((uint64_t)a.hi-rhs),a.lo-b.lo};return (uint64_t)a.hi<rhs;}
int main(void){Words o;CHECK(!sub((Words){2,0},(Words){0,1},&o)&&o.hi==1&&o.lo==UINT32_MAX);printf("Difference=%08" PRIX32 "%08" PRIX32 "\n",o.hi,o.lo);CHECK(sub((Words){0,0},(Words){0,1},&o)&&o.hi==UINT32_MAX&&o.lo==UINT32_MAX);puts("Borrow-out PASS");}
