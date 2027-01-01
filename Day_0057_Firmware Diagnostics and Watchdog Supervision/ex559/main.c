#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"FAIL line %d: %s\n",__LINE__,#x); exit(EXIT_FAILURE); } } while(0)
#include "diag.h"
int main(void){uint8_t p[10];Crash c={0x08012345,3},o={0};encode(p,c);CHECK(decode(p,10,&o)&&o.pc==c.pc&&o.cause==3);for(size_t i=0;i<10;++i){for(unsigned b=0;b<8;++b){p[i]^=(uint8_t)(1U<<b);CHECK(!decode(p,10,&o)&&o.pc==c.pc);p[i]^=(uint8_t)(1U<<b);}}puts("80 single-bit corruptions rejected; retained record: PASS");}
