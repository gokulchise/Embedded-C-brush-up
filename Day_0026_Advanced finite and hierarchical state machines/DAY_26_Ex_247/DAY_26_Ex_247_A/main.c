#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include "flash.h"
int main(void)
{
    Flash f; flash_init(&f);
    assert(flash_program(&f,31U,0xA0U));
    assert(flash_program(&f,32U,0x55U));
    assert(!flash_program(&f,31U,0xFFU));
    assert(!flash_program(&f,FLASH_SIZE,0U));
    assert(!flash_erase(&f,BLOCKS));
    assert(flash_erase(&f,0U));
    assert(f.bytes[31]==0xFFU && f.bytes[32]==0x55U);
    puts("0-to-1 write rejected; adjacent block preserved: PASS");
}
