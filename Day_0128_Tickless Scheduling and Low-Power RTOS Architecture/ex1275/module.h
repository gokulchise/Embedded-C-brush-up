#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
typedef struct
{
    unsigned pending;
}
Wake;
bool capture(Wake *w,unsigned snapshot);
unsigned take(Wake *w,unsigned mask);
#endif
