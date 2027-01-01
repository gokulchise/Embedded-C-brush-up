#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>

#include "identity.h"
int main(void) {
    assert(A_Private() != B_Private());
    assert(A_Shared() == B_Shared());
    int count = 7;
    assert(count == 7 && *A_Shared() == 42);
    puts("Private identities distinct; external identity shared: PASS");
}

