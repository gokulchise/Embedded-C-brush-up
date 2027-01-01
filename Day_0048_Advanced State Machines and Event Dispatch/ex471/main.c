#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"FAIL %s:%d: %s\n",__FILE__,__LINE__,#x); exit(EXIT_FAILURE); } } while(0)
enum { START=1,STOP=2,TRIP=4 };
static unsigned take(unsigned *pending){unsigned e=(*pending&TRIP)?TRIP:(*pending&STOP)?STOP:(*pending&START)?START:0;*pending &= ~e;return e;}
int main(void){unsigned p=0;p|=START;p|=TRIP;p|=STOP;p|=START;CHECK(take(&p)==TRIP);CHECK(take(&p)==STOP);CHECK(take(&p)==START);CHECK(take(&p)==0);puts("TRIP -> STOP -> START; coalescing: PASS");}
