#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdatomic.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"FAIL %s:%d %s\n",__FILE__,__LINE__,#x); exit(EXIT_FAILURE); } } while(0)
static uint16_t elapsed(uint16_t a, uint16_t b)
{
    return (uint16_t)((uint32_t)b-(uint32_t)a);
}
int main(void)
{
    CHECK(elapsed(65530, 4)==10);
    CHECK(elapsed(100, 150)==50);
    CHECK(elapsed(0, 0)==0);
    for(uint32_t i=0;i<65536;i++)CHECK(elapsed((uint16_t)i, (uint16_t)(i+10U))==10);
    puts("65536 starting positions; rollover interval=10: PASS");
}
