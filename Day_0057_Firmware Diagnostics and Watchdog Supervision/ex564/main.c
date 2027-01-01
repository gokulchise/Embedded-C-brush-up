#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"FAIL line %d: %s\n",__LINE__,#x); exit(EXIT_FAILURE); } } while(0)
#include "diag.h"
int main(void){Health h={.epoch=1};CHECK(vote(&h,1,1));CHECK(vote(&h,1,2));CHECK(vote(&h,1,4));CHECK(h.votes==7);CHECK(advance(&h)&&h.votes==0);CHECK(!vote(&h,1,7));CHECK(!vote(&h,2,8));h.epoch=UINT32_MAX;CHECK(!advance(&h));puts("Epoch-tagged votes, stale rejection and exhaustion: PASS");}
