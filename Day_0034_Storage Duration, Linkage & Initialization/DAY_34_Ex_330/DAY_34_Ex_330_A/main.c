#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>

static const uint16_t readings[] = {100,200,300};
static uint16_t read_value(const uint16_t *p){return *p;}
typedef struct {const uint16_t *p; uint16_t (*read)(const uint16_t *);} Entry;
static const Entry entry = { &readings[1], read_value };
int main(void){assert(entry.read(entry.p)==200U); puts("Static address constants: value=200; PASS");}

