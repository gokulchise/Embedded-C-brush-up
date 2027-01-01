#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <threads.h>
typedef enum
{
    ACQUIRED,BUSY,ERROR
}
Result;
Result try_acquire(mtx_t *m);
#endif
