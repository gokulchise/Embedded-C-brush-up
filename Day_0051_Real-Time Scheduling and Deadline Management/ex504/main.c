#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <inttypes.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"FAIL %s:%d: %s\n",__FILE__,__LINE__,#x); exit(EXIT_FAILURE); } } while (0)
static bool feasible(uint32_t c1,uint32_t t1,uint32_t c2,uint32_t t2){if(!t1||!t2||c1>t1||c2>t2)return false;return (uint64_t)c1*t2<=(uint64_t)(t2-c2)*t1;}
int main(void){CHECK(feasible(1,4,2,5));CHECK(feasible(1,2,2,4));CHECK(!feasible(3,4,2,5));CHECK(!feasible(1,0,1,2));CHECK(feasible(UINT32_MAX,UINT32_MAX,0,UINT32_MAX));puts("Utilization 0.65 accepted; 1.00 accepted; 1.15 rejected: PASS");}
