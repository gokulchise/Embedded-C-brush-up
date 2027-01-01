#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>

int main(void){for(unsigned a=0;a<16;++a)for(unsigned b=0;b<16;++b)for(unsigned c=0;c<16;++c){unsigned min=a<b?a:b;min=min<c?min:c;unsigned max=a>b?a:b;max=max>c?max:c;assert(median((uint16_t)a,(uint16_t)b,(uint16_t)c)==a+b+c-min-max);}puts("4096 median triples: PASS");}
