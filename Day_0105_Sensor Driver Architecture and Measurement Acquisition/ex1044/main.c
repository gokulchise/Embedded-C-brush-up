#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>

int main(void){for(unsigned a=0;a<256;++a)for(unsigned b=0;b<256;++b){Tracker t={(uint8_t)a,true,0};unsigned d=(b+256-a)%256;bool ok=d>0&&d<128;assert(accept(&t,(uint8_t)b)==ok);assert(t.seq==(ok?b:a));assert(t.missed==(ok?d-1:0));}Tracker t={0,true,UINT32_MAX-1};assert(accept(&t,4)&&t.missed==UINT32_MAX);puts("65536 sequence pairs; saturation: PASS");}
