#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"FAIL line %d: %s\n",__LINE__,#x); exit(EXIT_FAILURE); } } while(0)
#include "boot.h"
int main(void){uint8_t p[16]={'F','W','0','1'};put32(p+4,7);put32(p+8,12);put32(p+12,1024);Manifest m={0};CHECK(manifest(p,16,&m));CHECK(m.board==7&&m.version==12&&m.length==1024);for(size_t i=0;i<16;++i)CHECK(!manifest(p,i,&m));put32(p+12,4097);CHECK(!manifest(p,16,&m)&&m.length==1024);puts("Board=7 version=12 length=1024; malformed rollback: PASS");}
