#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>

uint32_t initialized=123U;
uint32_t zero_buffer[64];
const uint32_t table[4]={1,2,3,4};
int main(void){assert(initialized==123U && zero_buffer[63]==0U && table[3]==4U); printf("Initialized=%" PRIu32 " zero=%" PRIu32 " table=%" PRIu32 "; PASS\n",initialized,zero_buffer[63],table[3]);}

