#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <inttypes.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"FAIL %s:%d: %s\n",__FILE__,__LINE__,#x); exit(EXIT_FAILURE); } } while (0)
typedef enum { BEFORE, EQUAL, AFTER, AMBIGUOUS } Order;
static Order order(uint32_t a,uint32_t b){uint32_t d=a-b;if(!d)return EQUAL;if(d==UINT32_C(0x80000000))return AMBIGUOUS;return d<UINT32_C(0x80000000)?AFTER:BEFORE;}
int main(void){CHECK(order(1,UINT32_MAX)==AFTER);CHECK(order(UINT32_MAX,1)==BEFORE);CHECK(order(1,1)==EQUAL);CHECK(order(0,UINT32_C(0x80000000))==AMBIGUOUS);puts("Wrap ordering, equality and half-range ambiguity: PASS");}
