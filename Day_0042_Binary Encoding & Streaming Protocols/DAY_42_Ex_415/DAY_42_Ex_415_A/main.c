#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <inttypes.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"%s:%d: %s failed\n",__FILE__,__LINE__,#x); exit(EXIT_FAILURE); } } while(0)
#include "protocol.h"
int main(void){Collector c={0};CHECK(feed(&c,0)==BAD&&feed(&c,9)==BAD);CHECK(feed(&c,3)==MORE&&feed(&c,0x11)==MORE&&feed(&c,0x22)==MORE&&feed(&c,0x33)==READY);CHECK(feed(&c,4)==BUSY&&c.data[2]==0x33);consume(&c);CHECK(feed(&c,1)==MORE&&feed(&c,0xAA)==READY);puts("3-byte frame; busy, invalid length, consume: PASS");}
