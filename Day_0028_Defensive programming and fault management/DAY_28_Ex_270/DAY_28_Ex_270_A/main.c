#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <inttypes.h>
#include <string.h>
#include <stdlib.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"FAIL line %d: %s\n",__LINE__,#x); exit(EXIT_FAILURE); } } while (0)
typedef struct { uint8_t tx[3]; size_t n; } Spi;
static uint8_t exchange(Spi *s,uint8_t tx)
{
    static const uint8_t rx[]={0x00,0x12,0x34}; CHECK(s->n<3);
    size_t i=s->n++; s->tx[i]=tx; return rx[i];
}
static uint16_t read_register(Spi *s)
{
    (void)exchange(s,0xA0U); uint8_t hi=exchange(s,0xFFU); uint8_t lo=exchange(s,0xFFU);
    return (uint16_t)(((uint16_t)hi<<8U)|lo);
}
int main(void)
{
    Spi s={0}; uint16_t value=read_register(&s);
    CHECK(value==0x1234U && s.n==3 && s.tx[0]==0xA0 && s.tx[1]==0xFF && s.tx[2]==0xFF);
    printf("TX: A0 FF FF; RX measurement=0x%04X; PASS\n",(unsigned)value);
}
