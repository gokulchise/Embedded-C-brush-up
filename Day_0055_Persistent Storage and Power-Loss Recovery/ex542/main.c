#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"FAIL line %d: %s\n",__LINE__,#x); exit(EXIT_FAILURE); } } while (0)
static bool store(uint8_t p[5],bool corrupt,bool fail_marker){const uint8_t body[]={0xA5,1,0,100};memcpy(p,body,4);if(corrupt)p[3]&=0xF0;if(memcmp(p,body,4)!=0)return false;if(fail_marker)return false;p[4]=0;return p[4]==0;}
int main(void){for(unsigned f=0;f<3;++f){uint8_t p[5];memset(p,255,5);CHECK(store(p,f==1,f==2)==(f==0));CHECK(p[4]==(f==0?0:255));}puts("Body readback before commit; both failures: PASS");}
