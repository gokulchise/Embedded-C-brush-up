#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>

int main(void){for(unsigned a=0;a<64;++a)for(unsigned b=0;b<64;++b){Gate g={(uint16_t)a,true};bool ok=abs((int)a-(int)b)<=7;assert(accept(&g,(uint16_t)b,7)==ok);assert(g.raw==(ok?b:a));}puts("4096 slew-rate pairs: PASS");}
