#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"FAIL line %d: %s\n",__LINE__,#x); exit(EXIT_FAILURE); } } while(0)
#include "boot.h"
int main(void){CHECK(vectors(0x20020000,0x08010101,0x08010000,4096));CHECK(!vectors(0x20020004,0x08010101,0x08010000,4096));CHECK(!vectors(0x2001FFF4,0x08010101,0x08010000,4096));CHECK(!vectors(0x20020000,0x08010100,0x08010000,4096));CHECK(!vectors(0x20020000,0x08011001,0x08010000,4096));puts("MSP alignment/range and Thumb reset vector: PASS");}
