#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <inttypes.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"%s:%d: %s failed\n",__FILE__,__LINE__,#x); exit(EXIT_FAILURE); } } while(0)
#include "protocol.h"
int main(void){uint8_t a[]={3,0x11,0x22,2,0x33},out[4]={0},expected[]={0x11,0x22,0,0x33},bad[]={3,1},zero[]={2,0};size_t n=0;CHECK(cobs(a,5,out,4,&n)&&n==4&&!memcmp(out,expected,4));CHECK(!cobs(a,5,out,3,&n)&&!cobs(bad,2,out,4,&n)&&!cobs(zero,2,out,4,&n)&&n==4&&!memcmp(out,expected,4));puts("11 22 00 33; malformed/capacity rollback: PASS");}
