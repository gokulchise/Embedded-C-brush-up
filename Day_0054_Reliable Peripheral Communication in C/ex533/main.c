#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"FAIL line %d: %s\n",__LINE__,#x); exit(EXIT_FAILURE); } } while (0)
typedef struct{uint32_t delay,cap;unsigned left;} Retry;
static bool next(Retry *r,uint32_t *out){if(!r||!out||!r->left||!r->delay||r->delay>r->cap)return false;*out=r->delay;--r->left;r->delay=r->delay>r->cap/2U?r->cap:r->delay*2U;return true;}
int main(void){Retry r={100,800,5};uint32_t expected[]={100,200,400,800,800},v=0;for(size_t i=0;i<5;++i){CHECK(next(&r,&v)&&v==expected[i]);printf("%u ", (unsigned)v);}CHECK(!next(&r,&v));puts("ms; cap and retry budget: PASS");}
