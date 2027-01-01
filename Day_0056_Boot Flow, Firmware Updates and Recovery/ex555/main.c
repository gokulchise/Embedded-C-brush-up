#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"FAIL line %d: %s\n",__LINE__,#x); exit(EXIT_FAILURE); } } while(0)
#include "boot.h"
int main(void){Boot b={.slot={{true,true,1,0},{true,false,2,1}},.running=-1};CHECK(!confirm(&b,1,2));CHECK(launch(&b)==1);CHECK(!confirm(&b,0,1));CHECK(!confirm(&b,1,3));CHECK(confirm(&b,1,2));b.running=-1;CHECK(launch(&b)==1);puts("Confirmation bound to slot and version: PASS");}
