#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"FAIL line %d: %s\n",__LINE__,#x); exit(EXIT_FAILURE); } } while(0)
#include "boot.h"
int main(void){Boot b={.slot={{true,true,1,0},{true,false,2,2}},.running=-1};CHECK(choose(&b)==1);b.slot[1].attempts=0;CHECK(choose(&b)==0);b.slot[0].valid=false;CHECK(choose(&b)==-1);puts("Trial B -> confirmed A -> recovery: PASS");}
