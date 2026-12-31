#include <assert.h>
#include <stdbool.h>
#include <stdint.h>
#include <inttypes.h>
#include <stddef.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(void) {
    uint32_t value = UINT32_C(0x12345678);
    const unsigned char *bytes = (const unsigned char *)&value;
    printf("CHAR_BIT=%d; sizeof(uint32_t)=%zu\n", CHAR_BIT, sizeof value);
    for (size_t i=0; i<sizeof value; ++i) printf("%02X%s", (unsigned)bytes[i], i+1==sizeof value?"\n":" ");
    uint32_t copy=0; memcpy(&copy, bytes, sizeof copy); assert(copy==value);
    puts("Representation round trip: PASS");
}
