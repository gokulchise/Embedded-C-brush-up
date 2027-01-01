#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"FAIL line %d: %s\n",__LINE__,#x); exit(EXIT_FAILURE); } } while(0)
#include "boot.h"
int main(void){CHECK(extent(0x08010000,4096,0x08010000,4096));CHECK(!extent(0x08010000,4096,0x08010FFF,2));CHECK(!extent(0x08010000,4096,0x0800FFFF,1));CHECK(!extent(0x08010000,4096,0x08010000,0));CHECK(!extent(UINT32_MAX-3U,8,UINT32_MAX-1U,4));puts("Partition extent and address overflow: PASS");}
