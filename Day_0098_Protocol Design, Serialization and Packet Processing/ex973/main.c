#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>

int main(void){for(unsigned a=0;a<256;++a)for(unsigned d=0;d<256;++d){uint8_t b=(uint8_t)((a+d)%256);Relation r=d==0?DUPLICATE:d<128?NEWER:d==128?AMBIGUOUS:OLDER;assert(relation((uint8_t)a,b)==r);}puts("65536 sequence pairs; wrap and half-range: PASS");}
