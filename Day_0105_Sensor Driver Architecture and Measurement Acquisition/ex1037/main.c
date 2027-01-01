#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>

static bool read_id(void *ctx, uint8_t reg, uint8_t *v) {
    assert(reg == 15); *v = *(uint8_t *)ctx; return *v != 255;
}
int main(void) {
    for (unsigned i=0;i<256;++i) {
        uint8_t v=(uint8_t)i;
        assert(probe(read_id,&v,42)==(i==255?IO:i==42?OK:WRONG));
    }
    assert(probe(NULL,NULL,0)==INVALID);
    puts("256 identity outcomes: PASS");
}
