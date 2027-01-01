#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
typedef struct
{
    bool pending;
    uint32_t value;
}
Box;
bool notify(Box *b,uint32_t value,bool overwrite);
bool receive(Box *b,uint32_t *out);
#endif
