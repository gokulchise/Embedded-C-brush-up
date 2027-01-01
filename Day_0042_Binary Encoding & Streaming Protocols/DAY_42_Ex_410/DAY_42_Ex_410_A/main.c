#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <inttypes.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"%s:%d: %s failed\n",__FILE__,__LINE__,#x); exit(EXIT_FAILURE); } } while(0)
#include "protocol.h"
int main(void){uint8_t a[]={0xAC,2},max[]={255,255,255,255,15},over[]={128,0},bad[]={255,255,255,255,16};uint32_t v=0;size_t n=0;CHECK(leb(a,2,&v,&n)&&v==300&&n==2);printf("AC 02 = %" PRIu32 "\n",v);CHECK(leb(max,5,&v,&n)&&v==UINT32_MAX&&n==5);CHECK(!leb(a,1,&v,&n)&&!leb(over,2,&v,&n)&&!leb(bad,5,&v,&n)&&v==UINT32_MAX&&n==5);puts("Canonical encoding and rollback: PASS");}
