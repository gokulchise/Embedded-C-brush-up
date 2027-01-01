#include <assert.h>
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <inttypes.h>
#ifndef BUS
#define BUS 1
#endif
#ifndef SENSOR
#define SENSOR 1
#endif
#ifndef CHANNELS
#define CHANNELS 4
#endif
#define CAPACITY 8
_Static_assert((BUS==0||BUS==1)&&(SENSOR==0||SENSOR==1),"invalid flags");
_Static_assert(!SENSOR||BUS,"sensor requires bus");
_Static_assert(CHANNELS>0&&CHANNELS<=CAPACITY,"invalid channel count");
static uint16_t values[CAPACITY];
int main(void){for(size_t i=0;i<CHANNELS;++i)values[i]=(uint16_t)i;assert(values[CHANNELS-1]==CHANNELS-1);printf("Channels=%d Capacity=%d; PASS\n",CHANNELS,CAPACITY);}
