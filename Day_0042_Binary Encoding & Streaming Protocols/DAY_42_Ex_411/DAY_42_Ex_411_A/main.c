#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <inttypes.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"%s:%d: %s failed\n",__FILE__,__LINE__,#x); exit(EXIT_FAILURE); } } while(0)
#include "protocol.h"
int main(void){int32_t v[]={0,-1,1,-2,2,INT32_MIN,INT32_MAX};for(size_t i=0;i<sizeof v/sizeof v[0];++i){uint32_t z=zig(v[i]);CHECK(unzig(z)==v[i]);printf("%" PRId32 " -> %" PRIu32 "\n",v[i],z);}for(int32_t i=-32768;i<=32767;++i)CHECK(unzig(zig(i))==i);puts("ZigZag round trips: PASS");}
