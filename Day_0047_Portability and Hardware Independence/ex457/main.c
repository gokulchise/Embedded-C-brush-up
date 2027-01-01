#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <inttypes.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"FAIL %s:%d: %s\n", __FILE__, __LINE__, #x); exit(EXIT_FAILURE); } } while (0)
_Static_assert(CHAR_BIT==8,"Requires octets");
int main(void){const uint8_t data[]={0x00,0x80,0xFF};
    printf("Plain char signed: %s\n",CHAR_MIN<0?"yes":"no");
    for(size_t i=0;i<sizeof data;++i)printf("%02" PRIX8 "%s",data[i],i+1==sizeof data?"\n":" ");
    CHECK(data[1]==128U&&data[2]==255U);puts("Binary octets: PASS");}
