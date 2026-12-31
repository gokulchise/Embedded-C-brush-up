#include <assert.h>
#include <stdbool.h>
#include <stdint.h>
#include <inttypes.h>
#include <stddef.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int32_t decode_i16be(const uint8_t data[2]) {
    uint32_t u=((uint32_t)data[0]<<8U)|data[1];
    return u<=UINT32_C(32767)?(int32_t)u:(int32_t)u-INT32_C(65536);
}
int main(void) {
    uint8_t bytes[]={0xFE,0x93};
    printf("FE 93 -> %" PRId32 "\n",decode_i16be(bytes)); assert(decode_i16be(bytes)==-365);
    for (uint32_t u=0;u<65536U;++u) {
        uint8_t b[2]={(uint8_t)(u>>8U),(uint8_t)u};
        int32_t expect=(int32_t)(u&32767U)-(int32_t)(u&32768U);
        assert(decode_i16be(b)==expect);
    }
    puts("All 65536 encodings: PASS");
}
