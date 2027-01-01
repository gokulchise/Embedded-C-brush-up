#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"FAIL line %d: %s\n",__LINE__,#x); exit(EXIT_FAILURE); } } while (0)
static bool duration(uint32_t n, unsigned bits, uint32_t baud, uint64_t *us){
 if (!us || !baud || bits<7U || bits>12U) return false;
 uint64_t numerator=(uint64_t)n*bits*1000000U;
 *us=numerator/baud+(numerator%baud!=0U); return true;
}
int main(void){uint64_t us=0; CHECK(duration(10,10,115200,&us)&&us==869); printf("10 bytes at 115200 baud, 8N1: %llu us\n",(unsigned long long)us); CHECK(!duration(1,10,0,&us)&&us==869); CHECK(duration(0,10,9600,&us)&&us==0); CHECK(duration(UINT32_MAX,12,1,&us)); puts("Duration and invalid framing: PASS");}
