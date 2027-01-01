#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <inttypes.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"FAIL %s:%d: %s\n", __FILE__, __LINE__, #x); exit(EXIT_FAILURE); } } while (0)
static uint32_t multiply(uint16_t a,uint16_t b){return (uint32_t)a*(uint32_t)b;}
int main(void){CHECK(multiply(0,65535)==0);CHECK(multiply(1000,2000)==2000000U);
    uint32_t v=multiply(UINT16_MAX,UINT16_MAX);CHECK(v==UINT32_C(4294836225));
    printf("65535 * 65535 = %" PRIu32 "\n",v);puts("Widen before multiplication: PASS");}
