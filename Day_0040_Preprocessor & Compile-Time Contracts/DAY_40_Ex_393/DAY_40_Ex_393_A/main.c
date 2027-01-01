#include <assert.h>
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <inttypes.h>
static unsigned calls;
static uint32_t u16(uint16_t x){return x;}
static uint32_t u32(uint32_t x){return x;}
#define VALUE(x) _Generic((x),uint16_t:u16,uint32_t:u32)(x)
static uint16_t next(void){++calls;return 3500;}
int main(void){assert(VALUE(next())==3500U&&calls==1U);assert(VALUE(UINT32_C(400000))==400000U);
#ifdef BAD_TYPE
(void)VALUE((void *)0);
#endif
puts("Typed dispatch and single evaluation: PASS");}
