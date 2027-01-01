#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
typedef struct
{
    uint32_t gen;
    bool active;
}
Transfer;
bool begin(Transfer *t,uint32_t *token);
bool cancel(Transfer *t,bool quiescent);
bool complete(Transfer *t,uint32_t token);
#endif
