#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"FAIL line %d: %s\n",__LINE__,#x); exit(EXIT_FAILURE); } } while(0)
#include "boot.h"
int main(void){CHECK(admit((Manifest){7,12,1024},7,12));CHECK(admit((Manifest){7,13,4096},7,12));CHECK(!admit((Manifest){7,11,1024},7,12));CHECK(!admit((Manifest){8,12,1024},7,12));CHECK(!admit((Manifest){7,12,0},7,12));puts("Compatibility and minimum version: PASS");}
