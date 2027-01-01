#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <inttypes.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"FAIL %s:%d: %s\n", __FILE__, __LINE__, #x); exit(EXIT_FAILURE); } } while (0)
#ifndef CHANNELS
#define CHANNELS 4
#endif
#ifndef CLOCK_HZ
#define CLOCK_HZ 84000000
#endif
_Static_assert(CHAR_BIT==8,"Octets required");
_Static_assert(CHANNELS>=1 && CHANNELS<=8,"Invalid channel count");
_Static_assert(CLOCK_HZ>=1000000 && CLOCK_HZ<=168000000,"Invalid target clock");
static uint16_t samples[CHANNELS];
int main(void){CHECK(sizeof samples/sizeof samples[0]==CHANNELS);printf("Channels=%d clock=%d Hz; PASS\n",CHANNELS,CLOCK_HZ);}
