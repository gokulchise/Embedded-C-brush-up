#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"FAIL line %d: %s\n",__LINE__,#x); exit(EXIT_FAILURE); } } while(0)
#include "boot.h"
int main(void){Assembly a={.total=4};const uint8_t p[]={1,2,3,4};CHECK(!eligible(&a));CHECK(append(&a,0,p,2));a.verified=true;CHECK(!eligible(&a));CHECK(append(&a,2,p+2,2));CHECK(!eligible(&a));a.verified=true;CHECK(eligible(&a));a.verified=false;CHECK(!eligible(&a));puts("Incomplete, unverified and invalidated images blocked: PASS");}
