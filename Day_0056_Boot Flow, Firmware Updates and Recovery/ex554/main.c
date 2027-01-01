#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"FAIL line %d: %s\n",__LINE__,#x); exit(EXIT_FAILURE); } } while(0)
#include "boot.h"
int main(void){Boot b={.slot={{true,true,1,0},{true,false,2,2}},.running=-1};CHECK(launch(&b)==1&&b.slot[1].attempts==1);CHECK(launch(&b)==-1);b.running=-1;CHECK(launch(&b)==1&&b.slot[1].attempts==0);b.running=-1;CHECK(launch(&b)==0);puts("Two trial launches; next boot falls back: PASS");}
