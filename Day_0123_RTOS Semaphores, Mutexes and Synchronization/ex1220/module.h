#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
typedef struct
{
    unsigned owner,depth;
}
Mutex;
bool lock(Mutex *m,unsigned id);
bool unlock(Mutex *m,unsigned id);
#endif
