#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>

typedef struct {uint32_t magic,boots,check;} Retained;
typedef struct {unsigned pending; Retained saved;} Device;
#define MAGIC UINT32_C(0xABCD1234)
static uint32_t check(uint32_t count){return MAGIC ^ count ^ UINT32_C(0x5A5A5A5A);}
static void reset(Device *d,bool cold){d->pending=0;if(cold || d->saved.magic!=MAGIC || d->saved.check!=check(d->saved.boots)){d->saved=(Retained){MAGIC,0,check(0)};}if(d->saved.boots<UINT32_MAX)++d->saved.boots;d->saved.check=check(d->saved.boots);}
int main(void){Device d={0}; reset(&d,true);d.pending=7;reset(&d,false);assert(d.pending==0U && d.saved.boots==2U);d.saved.check^=1U;reset(&d,false);assert(d.saved.boots==1U);puts("Cold/warm reset, corrupted retention: PASS");}

