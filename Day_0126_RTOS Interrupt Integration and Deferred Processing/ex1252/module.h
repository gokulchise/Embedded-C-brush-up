#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
typedef struct
{
    bool masked,saved[4];
    unsigned depth;
}
Critical;
bool enter(Critical *c,unsigned *token);
bool leave(Critical *c,unsigned token);
#endif
