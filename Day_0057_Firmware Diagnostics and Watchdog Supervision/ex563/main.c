#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"FAIL line %d: %s\n",__LINE__,#x); exit(EXIT_FAILURE); } } while(0)
#include "diag.h"
int main(void){CHECK(window(0,true)==WAIT);CHECK(window(39,true)==WAIT);CHECK(window(40,true)==FEED);CHECK(window(99,true)==FEED);CHECK(window(100,true)==EXPIRED);CHECK(window(50,false)==MISSING);puts("Feed window [40,100); early/late/unhealthy: PASS");}
