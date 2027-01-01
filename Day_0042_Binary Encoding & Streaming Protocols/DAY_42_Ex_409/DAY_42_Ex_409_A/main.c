#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <inttypes.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"%s:%d: %s failed\n",__FILE__,__LINE__,#x); exit(EXIT_FAILURE); } } while(0)
#include "protocol.h"
int main(void){uint8_t a[3];int32_t x,y;CHECK(pack12(-365,1250,a));printf("%02X %02X %02X\n",(unsigned)a[0],(unsigned)a[1],(unsigned)a[2]);CHECK(unpack12(a,3,&x,&y)&&x==-365&&y==1250);for(int32_t i=-2048;i<=2047;++i){CHECK(pack12(i,-1-i,a));CHECK(unpack12(a,3,&x,&y)&&x==i&&y==-1-i);}CHECK(!pack12(2048,0,a));puts("4096 pairs and range rejection: PASS");}
