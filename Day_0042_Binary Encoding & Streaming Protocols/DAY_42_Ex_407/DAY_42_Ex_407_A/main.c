#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <inttypes.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"%s:%d: %s failed\n",__FILE__,__LINE__,#x); exit(EXIT_FAILURE); } } while(0)
#include "protocol.h"
int main(void){uint8_t a[]={0xB2,0x60}; Reader r={a,16,0};uint32_t x=0;CHECK(read_bits(&r,3,&x)&&x==5);printf("First field=%" PRIu32 "\n",x);CHECK(read_bits(&r,9,&x)&&x==294);printf("Second field=%" PRIu32 "\n",x);CHECK(!read_bits(&r,5,&x)&&r.pos==12&&x==294);CHECK(read_bits(&r,0,&x)&&x==0);puts("Cursor rollback: PASS");}
