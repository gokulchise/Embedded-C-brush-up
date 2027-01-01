#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

int main(void)
{
    assert(vector_ok(0x20020000,0x08008001));
    assert(!vector_ok(0x20000000,0x08008001));
    assert(!vector_ok(0x20020004,0x08008001));
    assert(!vector_ok(0x20000008,0x08008000));
    assert(!vector_ok(0x20000008,0x08010001));
    assert(!vector_ok(0x20000008,0x08007fff));
    puts("6 vector boundary cases: PASS");
    return 0;
}
