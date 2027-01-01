#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <inttypes.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"%s:%d: FAIL: %s\n",__FILE__,__LINE__,#x); exit(EXIT_FAILURE); } } while (0)

static bool valid(uint8_t f){if((f&0xF8U)!=0U)return false;unsigned mode=f&6U;return (f&1U)?(mode==2U||mode==4U):mode==0U;}
int main(void){unsigned n=0;for(unsigned i=0;i<256;++i){bool ok=valid((uint8_t)i);CHECK(ok==(i==0||i==3||i==5));if(ok)++n;}printf("%u valid flags of 256; reserved and mode checks: PASS\n",n);}
