#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
typedef struct
{
    unsigned ids[4];
}
Registry;
bool create(Registry *r,unsigned id);
bool remove_task(Registry *r,unsigned id);
#endif
