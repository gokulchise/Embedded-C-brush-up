#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
typedef struct
{
    uint32_t generation;
    bool pending,exhausted;
}
Idle;
void changed(Idle *s,bool pending);
bool prepare(const Idle *s,uint32_t *token);
bool commit(const Idle *s,uint32_t token,bool wake_pending);
#endif
