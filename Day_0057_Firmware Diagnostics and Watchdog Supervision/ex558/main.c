#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"FAIL line %d: %s\n",__LINE__,#x); exit(EXIT_FAILURE); } } while(0)
#include "diag.h"
int main(void){CHECK(frame(0x20001000,0x20000000,0x20002000));CHECK(frame(0x20001FE0,0x20000000,0x20002000));CHECK(!frame(0x20001FE8,0x20000000,0x20002000));CHECK(!frame(0x20001004,0x20000000,0x20002000));CHECK(!frame(0x1FFFFFF8,0x20000000,0x20002000));puts("Basic 32-byte stack-frame extent and alignment: PASS");}
