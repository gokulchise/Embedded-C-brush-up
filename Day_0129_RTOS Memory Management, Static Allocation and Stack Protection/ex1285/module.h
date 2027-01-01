#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
typedef struct
{
    uint8_t data[16];
    bool held;
}
Buffer;
bool release(Buffer *b);
#endif
