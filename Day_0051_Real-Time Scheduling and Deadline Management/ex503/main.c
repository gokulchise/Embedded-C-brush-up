#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <inttypes.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"FAIL %s:%d: %s\n",__FILE__,__LINE__,#x); exit(EXIT_FAILURE); } } while (0)
int main(void){unsigned remaining=5,urgent=0,start=UINT_MAX,finish=0;for(unsigned t=0;t<7;++t){if(t==1)urgent=2;if(remaining){--remaining;}else if(urgent){if(start==UINT_MAX)start=t;--urgent;if(!urgent)finish=t+1;}}CHECK(start==5&&finish==7);CHECK(start-1==4&&finish>4);printf("Urgent wait=%u response=%u; deadline 4 missed: PASS\n",start-1,finish-1);}
