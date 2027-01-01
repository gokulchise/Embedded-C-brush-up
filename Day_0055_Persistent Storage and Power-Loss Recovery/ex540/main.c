#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"FAIL line %d: %s\n",__LINE__,#x); exit(EXIT_FAILURE); } } while (0)
typedef enum{OLDER,EQUAL,NEWER,AMBIGUOUS} Order;
static Order compare(uint32_t a,uint32_t b){uint32_t d=a-b;if(!d)return EQUAL;if(d==UINT32_C(0x80000000))return AMBIGUOUS;return d<UINT32_C(0x80000000)?NEWER:OLDER;}
int main(void){CHECK(compare(0,UINT32_MAX)==NEWER);CHECK(compare(UINT32_MAX,0)==OLDER);CHECK(compare(42,42)==EQUAL);CHECK(compare(0,UINT32_C(0x80000000))==AMBIGUOUS);puts("Generation wrap, equality and half-range ambiguity: PASS");}
