#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"FAIL line %d: %s\n",__LINE__,#x); exit(EXIT_FAILURE); } } while(0)
#include "boot.h"
int main(void){Boot initial={.slot={{true,true,1,0},{true,false,2,2}},.running=-1};Boot b=initial;for(unsigned i=0;i<2;++i){CHECK(launch(&b)==1);b.running=-1;}CHECK(launch(&b)==0);puts("Failed trials: B B A");b=initial;CHECK(launch(&b)==1);CHECK(!confirm(&b,0,1));CHECK(confirm(&b,1,2));b.running=-1;CHECK(launch(&b)==1);puts("Confirmed trial: B B");b.running=-1;b.slot[0].valid=false;b.slot[1].valid=false;CHECK(launch(&b)==-1);puts("No eligible image -> recovery: PASS");}
