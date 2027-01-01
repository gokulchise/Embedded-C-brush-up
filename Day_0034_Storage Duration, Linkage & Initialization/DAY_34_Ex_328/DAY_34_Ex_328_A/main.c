#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>

#include "state.h"
int main(void) {
    assert(counter == 0 && offset == 5);
    ++counter; assert(counter == 1);
    printf("Counter=%d Offset=%d; tentative definitions: PASS\n",counter,offset);
}

