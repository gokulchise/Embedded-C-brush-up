#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <inttypes.h>
#include <string.h>
#include <stdlib.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"FAIL line %d: %s\n",__LINE__,#x); exit(EXIT_FAILURE); } } while (0)
#define RW UINT32_C(0x03)
#define W1C UINT32_C(0x30)
static bool compose(uint32_t snapshot,uint32_t mask,uint32_t value,uint32_t ack,uint32_t *word)
{
    if (!word || (mask & ~RW) || (value & ~mask) || (ack & ~W1C)) return false;
    *word=((snapshot & RW & ~mask)|value)|ack;
    return true;
}
static void write_mixed(uint32_t *reg,uint32_t word)
{
    *reg=(*reg & ~RW & ~(word & W1C)) | (word & RW);
}
int main(void)
{
    uint32_t reg=0xB1U,word=0;
    CHECK(compose(reg,2U,2U,0x10U,&word)); CHECK(word==0x13U);
    write_mixed(&reg,word); CHECK(reg==0xA3U);
    CHECK(!compose(reg,0x10U,0U,0U,&word)); CHECK(word==0x13U);
    printf("Write=0x%02" PRIX32 " Register=0x%02" PRIX32 "\nMixed RW/W1C: PASS\n",word,reg);
}
