#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
typedef enum
{
    REJECTED,ACQUIRED,WAITING
}
Result;
typedef struct
{
    unsigned owner,wait;
}
Mutex;
Result lock(Mutex *m,unsigned id);
bool unlock(Mutex *m,unsigned id);
bool cancel(Mutex *m,unsigned id);
int priority(const Mutex *m);
#endif
